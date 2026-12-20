import csv
from collections import deque
from contextlib import ExitStack
from concurrent.futures import ProcessPoolExecutor
from multiprocessing import get_context
from dataclasses import dataclass
from datetime import datetime
from pathlib import Path
from queue import Empty, SimpleQueue
import signal
from tempfile import mkdtemp
from threading import Event, Thread
import time
from typing import Optional

import rclpy
from arm_controller.msg import JointReference, MotionEvent
from motor_pcan.msg import ArmCommand, ArmState, MotorControlState
from rclpy.executors import SingleThreadedExecutor
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy
from rclpy.signals import SignalHandlerOptions

from .plotting import ArmPlot, save_motion_plot, initialize_plot_worker


JOINTS = ("big", "small", "wrist")
MOTOR_FIELDS = ('velocity_command_native', 'velocity_feedback_native', 'motor_kd', 'gravity_feedforward_nm', 'friction_feedforward_nm', 'total_feedforward_nm', 'modeled_total_torque_nm', 'feedback_torque_nm', 'feedback_age_sec')
STREAMS = ("state", "command", "reference")
MOTION_PRE_SEC = 0.25
MOTION_POST_SEC = 1.0
MOTION_HISTORY_SEC = 15.0  # Retain history for delayed motion-start event delivery.
TIME_COLUMNS = (
    "elapsed_sec", "recording_started_at_iso8601", "received_at_iso8601", "received_unix_ns",
)
STATE_COLUMNS = (
    *TIME_COLUMNS, "stamp_sec", "stamp_nanosec",
    *(f"{joint}_feedback_stamp_ns" for joint in JOINTS),
    *(f"{joint}_feedback_tick" for joint in JOINTS),
    *(f"{joint}_feedback_age_sec" for joint in JOINTS),
    *(f"{joint}_angle_deg" for joint in JOINTS),
    *(f"{joint}_velocity_deg_s" for joint in JOINTS),
)
REFERENCE_COLUMNS = (
    *TIME_COLUMNS, "stamp_sec", "stamp_nanosec",
    *(f"{joint}_reference_angle_deg" for joint in JOINTS),
    *(f"{joint}_reference_velocity_deg_s" for joint in JOINTS),
    *(f"{joint}_reference_acceleration_deg_s2" for joint in JOINTS),
)


@dataclass
class MotionCapture:
    number: int
    mode: str
    start: float
    started_at: datetime
    samples: dict
    kp: tuple[float, float, float]
    kd: tuple[float, float, float]
    end: Optional[float] = None
    capture_until: Optional[float] = None
    outcome: str = ""


class Recording:
    def __init__(self, directory, started_at, started_ns, files):
        self.state_file = files.enter_context(
            (directory / "joint_state.csv").open("x", newline="", encoding="utf-8"))
        self.velocity_file = files.enter_context(
            (directory / "velocity_command.csv").open("x", newline="", encoding="utf-8"))
        self.velocity_writer = csv.writer(self.velocity_file)
        self.velocity_writer.writerow((*TIME_COLUMNS, "stamp_sec", "stamp_nanosec", "enable_sequence",
            *(f"{j}_commanded_velocity_deg_s" for j in JOINTS),
            *(f"{j}_motor_kd" for j in JOINTS),
            *(f"{j}_commanded_angle_deg" for j in JOINTS),
            *(f"{j}_commanded_torque_nm" for j in JOINTS),
            *(f"{j}_reference_velocity_deg_s" for j in JOINTS),
            "control_mode", "friction_scale", "friction_allowed"))
        self.reference_file = files.enter_context(
            (directory / "joint_reference.csv").open("x", newline="", encoding="utf-8"))
        self.state_writer = csv.writer(self.state_file)
        self.reference_writer = csv.writer(self.reference_file)
        self.state_writer.writerow(STATE_COLUMNS)
        self.reference_writer.writerow(REFERENCE_COLUMNS)
        self.motor_file = files.enter_context(
            (directory / "motor_control.csv").open("x", newline="", encoding="utf-8"))
        self.motor_writer = csv.writer(self.motor_file)
        self.motor_writer.writerow((*TIME_COLUMNS, "stamp_sec", "stamp_nanosec", "enable_sequence",
            *(f"{j}_{field}" for field in MOTOR_FIELDS for j in JOINTS)))
        self.flush()
        self.started_at = started_at.isoformat(timespec="milliseconds")
        self.started_ns = started_ns
        self.buffers = {stream: deque(maxlen=50_000) for stream in STREAMS}
        self.motion_count = 0
        self.active_motion = None
        self.finishing_motions = []
        self.ready_motions = SimpleQueue()

    def stamp(self):
        return (time.monotonic_ns() - self.started_ns) / 1e9, time.time_ns()

    @staticmethod
    def received_text(wall):
        return datetime.fromtimestamp(wall / 1e9).astimezone().isoformat(timespec="milliseconds")

    def remember(self, stream, row):
        buffer = self.buffers[stream]
        buffer.append(row)
        cutoff = row[0] - MOTION_HISTORY_SEC
        while buffer and buffer[0][0] < cutoff:
            buffer.popleft()
        # ROS 回调同属单线程 executor，运动采样和事件顺序交接。
        if self.active_motion is not None:
            self.active_motion.samples[stream].append(row)
        for motion in self.finishing_motions:
            if row[0] <= motion.capture_until:
                motion.samples[stream].append(row)

    def on_state(self, msg):
        elapsed, wall = self.stamp()
        angles = tuple(msg.joint_angle)
        velocities = tuple(msg.joint_velocity)
        self.state_writer.writerow((elapsed, self.started_at, self.received_text(wall), wall,
                                    msg.stamp.sec, msg.stamp.nanosec,
                                    *(s.sec*1_000_000_000+s.nanosec for s in msg.feedback_stamp),
                                    *msg.feedback_tick,
                                    *((msg.stamp.sec-s.sec)+(msg.stamp.nanosec-s.nanosec)/1e9
                                      for s in msg.feedback_stamp),
                                    *angles, *velocities))
        source_time=elapsed+(msg.stamp.sec*1_000_000_000+msg.stamp.nanosec-wall)/1e9
        self.remember("state", (source_time, *angles, *velocities, (msg.stamp.sec, msg.stamp.nanosec)))

    def on_command(self, msg):
        elapsed, wall = self.stamp()
        self.velocity_writer.writerow((elapsed, self.started_at, self.received_text(wall), wall,
            msg.stamp.sec, msg.stamp.nanosec, msg.enable_sequence, *msg.joint_velocity, *msg.motor_kd,
            *msg.joint_angle, *msg.joint_torque, *msg.reference_joint_velocity,
            msg.control_mode, msg.friction_scale, msg.friction_allowed))
        torques = tuple(msg.joint_torque) # gravity feedforward, NOT total motor torque
        source_time=elapsed+(msg.stamp.sec*1_000_000_000+msg.stamp.nanosec-wall)/1e9
        self.remember("command", (source_time, *torques))

    def on_motor_control(self, msg):
        # CSV only: no plotting/history duplication. Native velocity units:
        # big rad/s, small turn/s, wrist rad/s; torque is motor output-shaft N*m.
        elapsed, wall = self.stamp()
        self.motor_writer.writerow((elapsed, self.started_at, self.received_text(wall), wall,
            msg.stamp.sec, msg.stamp.nanosec, msg.enable_sequence,
            *(value for field in MOTOR_FIELDS for value in getattr(msg, field))))

    def on_reference(self, msg):
        elapsed, wall = self.stamp()
        values = (*msg.joint_angle, *msg.joint_velocity, *msg.joint_acceleration)
        self.reference_writer.writerow((elapsed, self.started_at, self.received_text(wall),
                                        wall, msg.stamp.sec, msg.stamp.nanosec, *values))
        source_time=elapsed+(msg.stamp.sec*1_000_000_000+msg.stamp.nanosec-wall)/1e9
        self.remember("reference", (source_time, *values, (msg.stamp.sec, msg.stamp.nanosec)))

    def on_motion_event(self, msg):
        elapsed, wall = self.stamp()
        event_ns = msg.stamp.sec * 1_000_000_000 + msg.stamp.nanosec
        event_time = elapsed + (event_ns - wall) / 1e9
        if msg.event == "started":
            for motion in self.finishing_motions:
                motion.capture_until = min(motion.capture_until, max(motion.end, event_time))
            self.motion_count += 1
            cutoff = event_time - MOTION_PRE_SEC
            self.active_motion = MotionCapture(
                self.motion_count, msg.mode, event_time,
                datetime.fromtimestamp(event_ns / 1e9).astimezone(),
                {stream: [row for row in rows if row[0] >= cutoff]
                 for stream, rows in self.buffers.items()},
                kp=tuple(msg.kp), kd=tuple(msg.kd))
        elif self.active_motion is not None and self.active_motion.mode == msg.mode:
            motion = self.active_motion
            self.active_motion = None
            motion.end = max(motion.start, event_time)
            motion.capture_until = motion.end + MOTION_POST_SEC
            motion.outcome = msg.event
            self.finishing_motions.append(motion)

    def finish_ready(self, force=False):
        elapsed, _ = self.stamp()
        remaining = []
        for motion in self.finishing_motions:
            if force or elapsed >= motion.capture_until:
                self.ready_motions.put(motion)
            else:
                remaining.append(motion)
        self.finishing_motions = remaining

    def flush(self):
        self.motor_file.flush()
        self.velocity_file.flush()
        self.state_file.flush()
        self.reference_file.flush()


def export_ready_motions(recording, directory, logger, pool, jobs):
    for future, path in list(jobs.items()):
        if not future.done():
            continue
        try:
            future.result()
            logger.info(f"Saved motion plot to {path}")
        except Exception as error:
            logger.error(f"Could not save {path}: {error}")
        del jobs[future]
    while True:
        try:
            motion = recording.ready_motions.get_nowait()
        except Empty:
            return
        samples = [
            [(row[0] - motion.start, *row[1:]) for row in motion.samples[stream]
             if motion.start - MOTION_PRE_SEC <= row[0] <= motion.capture_until]
            for stream in STREAMS]
        duration = motion.end - motion.start
        timestamp = motion.started_at.strftime("%H-%M-%S-%f")[:-3]
        path = directory / f"motion_{motion.number:03d}_{timestamp}_{motion.mode.lower()}.png"
        gains = "  |  ".join(
            f"{joint}: Kp={kp}, Kd={kd}"
            for joint, kp, kd in zip(ArmPlot.joints, motion.kp, motion.kd))
        title = (f"Motion {motion.number:03d} | {motion.mode} | {motion.outcome} | {duration:.2f} s\n"
                 f"{motion.started_at.isoformat(timespec='milliseconds')}\nVelocity controller at start (Kp=position s^-1, Kd=motor native): {gains}")
        future=pool.submit(save_motion_plot,path,title,*samples,duration,MOTION_PRE_SEC,
                           motion.capture_until-motion.end)
        jobs[future]=path


def run(node, stopped, started_at, started_ns):
    output = Path(node.declare_parameter(
        "output_dir", str(Path.cwd() / "telemetry_logs")).value).expanduser()
    state_topic = node.declare_parameter("state_topic", "motor_node/arm/state").value
    command_topic = node.declare_parameter("command_topic", "motor_node/arm/command").value
    reference_topic = node.declare_parameter(
        "reference_topic", "arm_controller_node/joint_reference").value
    motion_event_topic = node.declare_parameter(
        "motion_event_topic", "arm_controller_node/motion_event").value

    output.mkdir(parents=True, exist_ok=True)
    directory = Path(mkdtemp(prefix=started_at.strftime("%Y-%m-%d_%H-%M-%S_"), dir=output))
    failures = []
    with ExitStack() as files:
        pool=files.enter_context(ProcessPoolExecutor(max_workers=1,
            mp_context=get_context("spawn"), initializer=initialize_plot_worker))
        jobs={}
        recording = Recording(directory, started_at, started_ns, files)
        sensor_qos = QoSProfile(depth=5, reliability=ReliabilityPolicy.BEST_EFFORT)
        node.create_subscription(MotorControlState, "motor_node/arm/motor_control",
                                 recording.on_motor_control, sensor_qos)
        node.create_subscription(ArmState, state_topic, recording.on_state, sensor_qos)
        node.create_subscription(JointReference, reference_topic, recording.on_reference, sensor_qos)
        node.create_subscription(ArmCommand, command_topic, recording.on_command, sensor_qos)
        node.create_subscription(MotionEvent, motion_event_topic, recording.on_motion_event, 32)
        node.create_timer(1.0, recording.flush)
        node.create_timer(0.10, recording.finish_ready)
        executor = SingleThreadedExecutor()
        executor.add_node(node)

        def spin():
            try:
                executor.spin()
            except Exception as error:
                failures.append(error)
                stopped.set()

        thread = Thread(target=spin, name="arm-telemetry-ros")
        logger = node.get_logger()
        logger.info(f"Recording {state_topic}, {command_topic}, and {reference_topic} to {directory}")
        thread.start()
        try:
            while not stopped.wait(0.10):
                export_ready_motions(recording, directory, logger, pool, jobs)
        finally:
            executor.shutdown()
            thread.join()
            recording.finish_ready(force=True)
            export_ready_motions(recording, directory, logger, pool, jobs)
            pool.shutdown(wait=True)
            export_ready_motions(recording, directory, logger, pool, jobs)

    node.get_logger().info(f"Saved CSV files and per-motion plots in {directory}")
    if failures:
        raise failures[0]


def main(args=None):
    started_at = datetime.now().astimezone()
    started_ns = time.monotonic_ns()
    stopped = Event()

    def request_stop(_signum, _frame):
        stopped.set()

    rclpy.init(args=args, signal_handler_options=SignalHandlerOptions.NO)
    node = Node("arm_telemetry_node")
    previous = {sig: signal.signal(sig, request_stop) for sig in (signal.SIGINT, signal.SIGTERM)}
    try:
        run(node, stopped, started_at, started_ns)
    finally:
        for sig, handler in previous.items():
            signal.signal(sig, handler)
        node.destroy_node()
        rclpy.try_shutdown()
