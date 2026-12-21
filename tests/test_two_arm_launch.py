"""Exercise real bringup logic with launch stubs; ROS itself is not required."""
from pathlib import Path
from types import ModuleType
import ast
import importlib.util
import re
import subprocess
import sys
import tempfile
import yaml

ROOT=Path(__file__).resolve().parents[1]


class Action:
    def __init__(self,*args,**kwargs): self.args,self.kwargs=args,kwargs


class LaunchConfiguration:
    def __init__(self,name): self.name=name
    def perform(self,context): return context[self.name]


def share(package): return str(ROOT/"src"/package)


for name,objects in {
    "ament_index_python":{},"ament_index_python.packages":{"get_package_share_directory":share},
    "launch":{"LaunchDescription":Action},
    "launch.actions":{"DeclareLaunchArgument":Action,"OpaqueFunction":Action,"SetEnvironmentVariable":Action},
    "launch.substitutions":{"LaunchConfiguration":LaunchConfiguration},
    "launch_ros":{},"launch_ros.actions":{"Node":Action},
}.items():
    module=ModuleType(name);module.__dict__.update(objects);sys.modules[name]=module

path=ROOT/"src/arm_bringup/launch/arms.launch.py"
spec=importlib.util.spec_from_file_location("two_arm_launch",path)
launch=importlib.util.module_from_spec(spec);spec.loader.exec_module(launch)


def flatten(values,prefix=""):
    result={}
    for key,value in values.items():
        key=prefix+key
        if isinstance(value,dict): result.update(flatten(value,key+"."))
        else: result[key]=value
    return result


def effective(node):
    result={}
    for layer in node.kwargs["parameters"]:
        if isinstance(layer,dict):result.update(flatten(layer))
        else:
            contents=yaml.safe_load(Path(layer).read_text(encoding="utf-8-sig"))
            entry=contents.get("/**/"+node.kwargs["name"],{})
            result.update(flatten(entry.get("ros__parameters",{})))
    return result


with tempfile.TemporaryDirectory(prefix="two-arms-") as folder:
    context={"controller":"velocity","arm_id":"both","record":"true","control":"true", "arm1_can":"can1","arm2_can":"can0",
        "arm1_params":str(ROOT/"src/arm_bringup/config/arm1.yaml"),
        "arm2_params":str(ROOT/"src/arm_bringup/config/arm2.yaml"),
        "log_dir":str(Path(folder)/"runtime"),"output_dir":str(Path(folder)/"telemetry")}
    nodes=launch.launch_arms(context)
    assert len(nodes)==6
    by_name={(n.kwargs["namespace"],n.kwargs["name"]):n for n in nodes}
    assert len(by_name)==6
    for arm,bus in [("arm1","can1"),("arm2","can0")]:
        motor=effective(by_name[arm,"motor_node"])
        assert motor["can_interface"]==bus
        assert motor["damiao_big_joint.motor_id"]==1
        assert motor["htdw_small_joint.motor_id"]==4
        assert motor["cubemars_wrist_joint.motor_id"]==3
        assert effective(by_name[arm,"arm_telemetry_node"])["output_dir"]==str(Path(folder)/"telemetry"/arm)
    # Arm2 overrides reproduce all existing tuning, not only selected PID values.
    for package,name,file in [("motor_pcan","motor_node","motor.yaml"),
                              ("arm_controller","arm_controller_node","arm_controller.yaml")]:
        baseline=yaml.safe_load((ROOT/"src"/package/"config"/file).read_text(encoding="utf-8-sig"))
        expected=flatten(baseline["/**/"+name]["ros__parameters"])
        actual=effective(by_name["arm2",name])
        overlay=yaml.safe_load((ROOT/"src/arm_bringup/config/arm2.yaml").read_text(encoding="utf-8-sig"))
        explicit=flatten(overlay["/**/"+name]["ros__parameters"])
        assert all(actual[k]==explicit.get(k,v) for k,v in expected.items()),name
    for arm in ("arm1","arm2"):
        motor=effective(by_name[arm,"motor_node"])
        controller=effective(by_name[arm,"arm_controller_node"])
        assert controller["controller_type"]=="velocity"
        assert controller["dynamics.mapping.big_slope"]==motor["joint_mapping.big.slope_deg_per_rad"]
        assert controller["dynamics.mapping.small_slope"]==motor["joint_mapping.small.slope_deg_per_turn"]
        assert controller["dynamics.mapping.wrist_slope"]==motor["joint_mapping.wrist.slope_deg_per_rad"]
    context["controller"]="dynamics"
    for node in launch.launch_arms(context):
        if node.kwargs["name"]=="arm_controller_node":assert effective(node)["controller_type"]=="dynamics"
    context["controller"]="invalid"
    try:launch.launch_arms(context);raise AssertionError("invalid controller accepted")
    except ValueError:pass
    context["controller"]="velocity"
    context["arm_id"]="2"
    assert len(launch.launch_arms(context))==3
    context.update(control="false",record="false")
    assert len(launch.launch_arms(context))==1
    context.update(arm_id="both",arm1_can="can0")
    try:launch.launch_arms(context)
    except ValueError:pass
    else:raise AssertionError("Duplicate bus accepted")
    context.update(arm1_can="can1",arm2_can="can_arm2")
    assert effective(launch.launch_arms(context)[1])["can_interface"]=="can_arm2"
    context["arm_id"]="3"
    try:launch.launch_arms(context)
    except ValueError:pass
    else:raise AssertionError("Invalid arm selected")
    declarations=launch.generate_launch_description().args[0]
    defaults={d.args[0]:d.kwargs["default_value"] for d in declarations if d.args and "default_value" in d.kwargs}
    assert defaults["arm_id"]=="2" and defaults["arm1_can"]=="can1" and defaults["arm2_can"]=="can0"
    # Check script syntax with an optional real bash, normalizing Windows checkout line endings.
    if len(sys.argv)>1:
        for name in ["start.sh","start_motor.sh","run_motor_log.sh","enable_and_lock_base.sh"]:
            script=Path(folder)/name
            script.write_text((ROOT/name).read_text(encoding="utf-8-sig"),encoding="utf-8",newline="\n")
            subprocess.run([sys.argv[1],"-n",str(script)],check=True)

controller=(ROOT/"src/arm_controller/src/ros/controller_node.cpp").read_text(encoding="utf-8-sig")
for name in ["kFeedbackTopic","kCommandTopic","kDisableService"]:
    value=re.search(name+r'\[\] = "([^"]+)"',controller).group(1)
    assert not value.startswith("/")
for file in (ROOT/"src/arm_bringup/launch").glob("*.py"):
    ast.parse(file.read_text(encoding="utf-8-sig"))
print("Two-arm node/bus/log isolation, arm2 parameter preservation, namespace paths and launch/script checks passed")
