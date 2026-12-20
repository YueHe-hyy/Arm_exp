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
    echo "错误：未找到新版本环境，请先按 docs/velocity-gravity-controller.md 构建 install" >&2
    exit 1
fi

# shellcheck disable=SC1090,SC1091
source /opt/ros/humble/setup.bash
# shellcheck disable=SC1090,SC1091
source "${WORKSPACE}/install/setup.bash"

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"

arm_id="${1:-${ARM_ID:-2}}"
case "$arm_id" in 1|2|both) ;; *) echo '机械臂编号应为1、2或both' >&2; exit 2 ;; esac
echo "只启动机械臂${arm_id}电机驱动 (ROS_DOMAIN_ID=${ROS_DOMAIN_ID})"

exec ros2 launch arm_bringup arms.launch.py arm_id:="$arm_id" control:=false record:=false \
    arm1_can:="${ARM1_CAN:-can1}" arm2_can:="${ARM2_CAN:-can0}" ros_domain_id:="${ROS_DOMAIN_ID}"
