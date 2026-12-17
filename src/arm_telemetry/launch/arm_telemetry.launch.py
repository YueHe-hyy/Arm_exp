from pathlib import Path

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def default_output_dir():
    for path in Path(__file__).resolve().parents:
        if (path / "src/arm_telemetry/package.xml").is_file():
            return str(path / "telemetry_logs")
    return str(Path.cwd() / "telemetry_logs")


def generate_launch_description():
    parameters = {
        "output_dir": ParameterValue(LaunchConfiguration("output_dir"), value_type=str),
        "show_plot": ParameterValue(LaunchConfiguration("show_plot"), value_type=bool),
        "window_sec": ParameterValue(LaunchConfiguration("window_sec"), value_type=float),
        "state_topic": ParameterValue(LaunchConfiguration("state_topic"), value_type=str),
        "command_topic": ParameterValue(LaunchConfiguration("command_topic"), value_type=str),
        "reference_topic": ParameterValue(LaunchConfiguration("reference_topic"), value_type=str),
        "motion_event_topic": ParameterValue(LaunchConfiguration("motion_event_topic"), value_type=str),
    }
    return LaunchDescription([
        DeclareLaunchArgument("output_dir", default_value=default_output_dir()),
        DeclareLaunchArgument("show_plot", default_value="true"),
        DeclareLaunchArgument("window_sec", default_value="15.0"),
        DeclareLaunchArgument("state_topic", default_value="/motor_node/arm/state"),
        DeclareLaunchArgument("command_topic", default_value="/motor_node/arm/command"),
        DeclareLaunchArgument("reference_topic", default_value="/arm_controller_node/joint_reference"),
        DeclareLaunchArgument("motion_event_topic", default_value="/arm_controller_node/motion_event"),
        Node(
            package="arm_telemetry",
            executable="arm_telemetry_node",
            name="arm_telemetry_node",
            output="screen",
            # 使用 ROS 系统 Python 依赖，避免用户目录的 NumPy 覆盖系统 ABI。
            additional_env={"PYTHONNOUSERSITE": "1"},
            parameters=[parameters],
        ),
    ])
