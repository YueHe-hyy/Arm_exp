"""Exercise CSV recording callbacks without ROS or a live motor."""
import ast
import csv
from contextlib import ExitStack
from datetime import datetime
from pathlib import Path
import sys
import tempfile
import time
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
with tempfile.TemporaryDirectory() as folder:
    directory = Path(folder)
    with ExitStack() as files:
        rec = module.Recording(directory, 15, datetime.now(), time.monotonic_ns(), files)
        msg = SimpleNamespace(stamp=SimpleNamespace(sec=1, nanosec=2), enable_sequence=3,
            joint_velocity=[1., 2., 3.], joint_torque=[.1, .2, .3], motor_kd=[1., 1., .2])
        rec.on_command(msg)
        msg.joint_angle = [135., -145., 125.]
        msg.feedback_stamp = [SimpleNamespace(sec=1, nanosec=0)]*3
        msg.feedback_tick = [0, 0, 0]
        rec.on_state(msg)
        for field in rec.motor_fields:
            setattr(msg, field, [1., 2., 3.])
        msg.friction_feedforward_nm = [0., .52, .05]
        msg.total_feedforward_nm = [.1, .72, .35]
        rec.on_motor_control(msg)
        rec.flush()
    for name in ("velocity_command.csv", "motor_control.csv", "torque_command.csv", "joint_state.csv"):
        with (directory/name).open(newline="", encoding="utf-8") as file:
            rows = list(csv.reader(file))
        assert len(rows) == 2, (name, rows)
        assert len(rows[0]) == len(rows[1]), name
    with (directory/"joint_state.csv").open(newline="", encoding="utf-8") as file:
        row=list(csv.DictReader(file))[0]
        assert int(row["big_feedback_stamp_ns"]) == 1_000_000_000
        assert float(row["big_feedback_age_sec"]) == 2e-9
    with (directory/"velocity_command.csv").open(newline="", encoding="utf-8") as file:
        row=list(csv.DictReader(file))[0]
        assert row["enable_sequence"] == "3"
        assert float(row["wrist_commanded_velocity_deg_s"]) == 3.0
    with (directory/"motor_control.csv").open(newline="", encoding="utf-8") as file:
        row=list(csv.DictReader(file))[0]
        assert float(row["small_friction_feedforward_nm"]) == .52
        assert float(row["wrist_friction_feedforward_nm"]) == .05
        assert float(row["small_total_feedforward_nm"]) == .72
print("telemetry CSV schema and callbacks passed")
