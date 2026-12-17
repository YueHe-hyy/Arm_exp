from pathlib import Path

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable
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
    ros_domain_id = LaunchConfiguration("ros_domain_id")
    parameter_file = LaunchConfiguration("params_file")
    default_parameter_file = PathJoinSubstitution(
        [FindPackageShare("motor_pcan"), "config", "motor.yaml"]
    )

    return LaunchDescription(
        [
            DeclareLaunchArgument(
                "params_file",
                default_value=default_parameter_file,
                description="Motor parameters and joint calibration YAML",
            ),
            DeclareLaunchArgument(
                "log_dir", default_value=default_log_dir(),
                description="Directory for the ROS node runtime logs",
            ),
            DeclareLaunchArgument(
                "ros_domain_id",
                default_value="0",
                description="DDS domain shared by the motor PC and remote controller",
            ),
            SetEnvironmentVariable(
                "RMW_IMPLEMENTATION", "rmw_cyclonedds_cpp"
            ),
            SetEnvironmentVariable("ROS_DOMAIN_ID", ros_domain_id),
            Node(
                package="motor_pcan",
                executable="motor_node",
                name="motor_node",
                output="both",
                additional_env={"ROS_LOG_DIR": log_dir},
                parameters=[parameter_file],
            ),
        ]
    )
