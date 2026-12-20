"""Exercise full-rate CSV recording without ROS; retain every delivered sample."""
import ast
import csv
from contextlib import ExitStack
from datetime import datetime
from pathlib import Path
import sys
import tempfile
from types import ModuleType, SimpleNamespace

source = Path(__file__).resolve().parents[1] / "src/arm_telemetry/arm_telemetry/recorder.py"
tree = ast.parse(source.read_text(encoding="utf-8-sig"))
tree.body = [node for node in tree.body if not (
    isinstance(node, ast.Import) and any(x.name.startswith("rclpy") for x in node.names)
    or isinstance(node, ast.ImportFrom) and (node.level or
        (node.module or "").startswith(("rclpy", "arm_controller", "motor_pcan"))))]
module = ModuleType("recording_under_test")
sys.modules[module.__name__] = module
exec(compile(tree, str(source), "exec"), module.__dict__)
BASE=1_800_000_000_000_000_000
stamp=lambda ns: SimpleNamespace(sec=(BASE+ns)//1_000_000_000,nanosec=(BASE+ns)%1_000_000_000)
with tempfile.TemporaryDirectory() as folder:
    directory=Path(folder)
    with ExitStack() as files:
        rec=module.Recording(directory,datetime.now(),0,files)
        rec.stamp=lambda:(.1,BASE+1_100_000_000)
        def state(angle):
            return SimpleNamespace(stamp=stamp(1_090_000_000),joint_angle=[angle,-145.,125.],
                joint_velocity=[1.,2.,3.],feedback_stamp=[stamp(1_088_000_000)]*3,
                feedback_tick=[18,18,18])
        for angle in range(20): rec.on_state(state(angle))
        command=SimpleNamespace(stamp=stamp(1_090_000_000),enable_sequence=3,
            joint_angle=[19.,-145.,125.],joint_velocity=[1.,2.,3.],joint_torque=[.1,.2,.3],
            motor_kd=[1.,1.,.2],reference_joint_velocity=[0.,1.,2.],
            control_mode=1,friction_scale=.5,friction_allowed=True)
        rec.on_command(command)
        rec.on_reference(SimpleNamespace(stamp=stamp(1_090_000_000),
            joint_angle=[19.,-145.,125.],joint_velocity=[0.,1.,2.],joint_acceleration=[0.,0.,0.]))
        rec.on_motor_control(SimpleNamespace(stamp=stamp(1_100_000_000), enable_sequence=3,
            **{field: [1.0, 2.0, 3.0] for field in module.MOTOR_FIELDS}))
        rec.flush()
        with (directory/"joint_state.csv").open(encoding="utf-8") as f:
            assert len(list(csv.reader(f)))==21
        assert len(rec.buffers["state"])==20
        assert rec.buffers["state"][-1][1]==19.
        assert abs(rec.buffers["state"][0][0]-.09)<1e-9
        rec.on_motion_event(SimpleNamespace(stamp=stamp(1_100_000_000),event="started",
            mode="MOVING_JOINT",kp=[1.,2.,3.],kd=[1.,1.,.2]))
        assert rec.active_motion is not None
        rec.on_motion_event(SimpleNamespace(stamp=stamp(1_200_000_000),event="completed",
            mode="MOVING_JOINT"))
        rec.finish_ready(force=True)
        motion=rec.ready_motions.get_nowait()
        assert motion.number==1 and motion.outcome=="completed"
        rec.on_motor_control(SimpleNamespace(stamp=stamp(1_100_000_000), enable_sequence=3,
            **{field: [1.0, 2.0, 3.0] for field in module.MOTOR_FIELDS}))
        rec.flush()
    assert {p.name for p in directory.iterdir()}=={
        "joint_state.csv","joint_reference.csv","velocity_command.csv","motor_control.csv"}
    for name in ("motor_control.csv","velocity_command.csv","joint_state.csv","joint_reference.csv"):
        with (directory/name).open(newline="",encoding="utf-8") as f:
            rows=list(csv.reader(f))
        assert len(rows)==(21 if name=="joint_state.csv" else 3 if name=="motor_control.csv" else 2),name
        assert all(len(row)==len(rows[0]) for row in rows[1:]),name
    with (directory/"joint_state.csv").open(encoding="utf-8") as f:
        row=list(csv.DictReader(f))[-1]
        assert float(row["big_angle_deg"])==19.
        assert float(row["big_feedback_age_sec"])==.002
    with (directory/"velocity_command.csv").open(encoding="utf-8") as f:
        row=list(csv.DictReader(f))[0]
        assert row["enable_sequence"]=="3"
        assert float(row["wrist_commanded_velocity_deg_s"])==3.
        assert float(row["small_commanded_torque_nm"])==.2
print("Full-rate recording, source timestamps, immediate motion events and motor diagnostic CSV schemas passed")
