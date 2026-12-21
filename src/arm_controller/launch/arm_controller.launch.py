from pathlib import Path

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def default_log_dir():
    # 支持普通安装和 --symlink-install，日志仍落在源码工作空间。
    for path in Path(__file__).resolve().parents:
        if (path / "src/motor_pcan/package.xml").is_file() and (
            path / "src/arm_controller/package.xml"
        ).is_file():
            return str(path / "runtime_logs")
    return str(Path.cwd() / "runtime_logs")


def generate_launch_description():
    log_dir = LaunchConfiguration("log_dir")
    default_parameter_file = PathJoinSubstitution(
        [FindPackageShare("arm_controller"), "config", "arm_controller.yaml"]
    )
    default_targets_file = PathJoinSubstitution(
        [FindPackageShare("arm_controller"), "config", "arm_targets.yaml"]
    )
    parameter_file = LaunchConfiguration("params_file")
    targets_file = LaunchConfiguration("targets_file")
    use_sim_time = LaunchConfiguration("use_sim_time")

    return LaunchDescription(
        [
            DeclareLaunchArgument("controller",default_value="velocity"),
            DeclareLaunchArgument("params_file", default_value=default_parameter_file),
            DeclareLaunchArgument("targets_file", default_value=default_targets_file),
            DeclareLaunchArgument(
                "log_dir", default_value=default_log_dir(),
                description="Directory for the ROS node runtime logs",
            ),
            DeclareLaunchArgument(
                "use_sim_time", default_value="false",
                description="Use simulation time (false when driving the real arm)",
            ),
            Node(
                package="arm_controller",
                executable="arm_controller_node",
                name="arm_controller_node",
                output="screen",
                additional_env={"ROS_LOG_DIR": log_dir},
                parameters=[parameter_file, targets_file, {"use_sim_time": use_sim_time,"controller_type": LaunchConfiguration("controller")}],
            ),
        ]
    )
