#!/usr/bin/env bash
# 启动 motor_pcan，并把全部输出（stdout+stderr）写入新建的日志文件夹。
# 日志目录: motor_logs/<时间戳>/motor_node.log
set -e
set -o pipefail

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

# 与 start.sh 使用相同的 DDS 实现和默认域。
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"

# 新建带时间戳的日志文件夹
arm_id="${1:-${ARM_ID:-2}}"
case "$arm_id" in 1|2) ;; *) echo '请选择单臂编号1或2' >&2; exit 2 ;; esac
LOG_DIR="${WORKSPACE}/motor_logs/arm${arm_id}/$(date +%Y%m%d_%H%M%S)"
mkdir -p "${LOG_DIR}"

echo "日志目录: ${LOG_DIR}"
echo "日志文件: ${LOG_DIR}/motor_node.log"
echo "（终端同步显示，Ctrl+C 退出；日志会一直写）"

# 关闭 ANSI 颜色，日志文件里是干净文本
export RCUTILS_COLORIZED_OUTPUT=0

# 全部输出同时写到日志文件 + 终端
ros2 launch arm_bringup arms.launch.py arm_id:="$arm_id" control:=false record:=false \
    arm1_can:="${ARM1_CAN:-can1}" arm2_can:="${ARM2_CAN:-can0}" \
    ros_domain_id:="${ROS_DOMAIN_ID}" 2>&1 | tee "${LOG_DIR}/motor_node.log"
