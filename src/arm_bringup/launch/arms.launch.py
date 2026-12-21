from pathlib import Path
import yaml

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def default_workspace():
    for path in Path(__file__).resolve().parents:
        if (path / "src/arm_bringup/package.xml").is_file():
            return path
    return Path.cwd()


def launch_arms(context):
    value=lambda name: LaunchConfiguration(name).perform(context)
    controller=value("controller")
    if controller not in ("velocity","dynamics"):
        raise ValueError("controller must be velocity or dynamics")
    selection=value("arm_id")
    if selection not in ("1", "2", "both"):
        raise ValueError("arm_id must be 1, 2 or both")
    arms=(1, 2) if selection=="both" else (int(selection),)
    record=value("record").lower()
    if record not in ("true", "false"):
        raise ValueError("record must be true or false")
    control=value("control").lower()
    if control not in ("true", "false"):
        raise ValueError("control must be true or false")
    can={i:value(f"arm{i}_can") for i in arms}
    if len(set(can.values()))!=len(can):
        raise ValueError("Each arm must use a different CAN interface")
    shares={p:Path(get_package_share_directory(p)) for p in ("motor_pcan","arm_controller")}
    nodes=[]
    for i in arms:
        namespace=f"arm{i}"
        override=Path(value(f"arm{i}_params"))
        if not override.is_file():
            raise FileNotFoundError(override)
        log_dir=Path(value("log_dir"))/namespace
        output_dir=Path(value("output_dir"))/namespace
        log_dir.mkdir(parents=True,exist_ok=True)
        common=dict(namespace=namespace,output="screen",additional_env={"ROS_LOG_DIR":str(log_dir)})
        # CLI CAN argument has final precedence; identical motor IDs remain bus-local.
        nodes.append(Node(package="motor_pcan",executable="motor_node",name="motor_node",
            parameters=[str(shares["motor_pcan"]/"config/motor.yaml"),str(override),
                        {"can_interface":can[i]}],**common))
        if control=="true":
            # Use exactly the driver's slope and coupling, including per-arm overrides.
            mapping={}
            for config in (shares["motor_pcan"]/"config/motor.yaml",override):
                params=yaml.safe_load(config.read_text(encoding="utf-8-sig"))["/**/motor_node"]["ros__parameters"]
                for axis,settings in params.get("joint_mapping",{}).items():
                    mapping.setdefault(axis,{}).update(settings)
            dynamics_mapping={"controller_type":controller,
                "dynamics.mapping.big_slope":mapping["big"]["slope_deg_per_rad"],
                "dynamics.mapping.small_slope":mapping["small"]["slope_deg_per_turn"],
                "dynamics.mapping.wrist_slope":mapping["wrist"]["slope_deg_per_rad"],
                "dynamics.mapping.big_to_small_ratio":mapping["small"]["big_to_small_compensation_ratio"]}
            nodes.append(Node(package="arm_controller",executable="arm_controller_node",name="arm_controller_node",
                parameters=[str(shares["arm_controller"]/"config/arm_controller.yaml"),
                            str(shares["arm_controller"]/"config/arm_targets.yaml"),str(override),dynamics_mapping],**common))
        if record=="true":
            nodes.append(Node(package="arm_telemetry",executable="arm_telemetry_node",name="arm_telemetry_node",
                parameters=[{"output_dir":str(output_dir)}],namespace=namespace,output="screen",
                additional_env={"ROS_LOG_DIR":str(log_dir),"PYTHONNOUSERSITE":"1"}))
    return nodes


def generate_launch_description():
    share=Path(get_package_share_directory("arm_bringup"))
    workspace=default_workspace()
    return LaunchDescription([
        DeclareLaunchArgument("controller",default_value="velocity",description="velocity or dynamics"),
        DeclareLaunchArgument("arm_id",default_value="2",description="1, 2 or both; defaults to tuned arm2"),
        DeclareLaunchArgument("arm1_can",default_value="can1"),
        DeclareLaunchArgument("arm2_can",default_value="can0"),
        DeclareLaunchArgument("arm1_params",default_value=str(share/"config/arm1.yaml")),
        DeclareLaunchArgument("arm2_params",default_value=str(share/"config/arm2.yaml")),
        DeclareLaunchArgument("record",default_value="true"),
        DeclareLaunchArgument("control",default_value="true",description="false for motor-only bringup"),
        DeclareLaunchArgument("log_dir",default_value=str(workspace/"runtime_logs")),
        DeclareLaunchArgument("output_dir",default_value=str(workspace/"telemetry_logs")),
        DeclareLaunchArgument("ros_domain_id",default_value="0"),
        SetEnvironmentVariable("RMW_IMPLEMENTATION","rmw_cyclonedds_cpp"),
        SetEnvironmentVariable("ROS_DOMAIN_ID",LaunchConfiguration("ros_domain_id")),
        OpaqueFunction(function=launch_arms),
    ])
