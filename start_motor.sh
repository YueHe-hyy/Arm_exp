#!/usr/bin/env bash
# 只启动电机驱动 motor_pcan（不含控制器）。
# 可通过环境变量 ROS_DOMAIN_ID 指定 DDS 域，默认 0。
set -e

WORKSPACE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ ! -f "/opt/ros/humble/setup.bash" ]; then
    echo "错误：未找到 /opt/ros/humble/setup.bash" >&2
    exit 1
fi
if [ ! -f "${WORKSPACE}/install/setup.bash" ]; then
    echo "错误：未找到 install/setup.bash，请先在 ${WORKSPACE} 执行 colcon build" >&2
    exit 1
fi

# shellcheck disable=SC1090,SC1091
source /opt/ros/humble/setup.bash
# shellcheck disable=SC1090,SC1091
source "${WORKSPACE}/install/setup.bash"

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"

echo "只启动电机驱动 motor_pcan  (ROS_DOMAIN_ID=${ROS_DOMAIN_ID})"

exec ros2 launch motor_pcan motor.launch.py ros_domain_id:="${ROS_DOMAIN_ID}"
