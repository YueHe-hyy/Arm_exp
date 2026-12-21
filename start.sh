#!/usr/bin/env bash
# 启动 motor_pcan、arm_controller 和 arm_telemetry。
set -e
set -o pipefail

workspace="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$workspace"

controller="${ARM_CONTROLLER:-velocity}"
case "$controller" in velocity|dynamics) ;; *) printf 'ARM_CONTROLLER must be velocity or dynamics\n' >&2; exit 2 ;; esac
arm_id="${ARM_ID:-2}"
case "${1:-}" in
    "") ;;
    --check) check_only=true ;;
    1|2|both) arm_id="$1"; [[ "${2:-}" != --check ]] || check_only=true ;;
    -h|--help)
        printf '用法：%s [1|2|both] [--check]\n' "$0"
        printf '%s\n' '默认2号臂can0；1号臂can1。ARM_CONTROLLER=velocity或dynamics选择控制器；ROS_DOMAIN_ID指定DDS域。'
        exit 0 ;;
    *) printf '未知参数：%s\n' "$1" >&2; exit 2 ;;
esac
case "$arm_id" in 1|2|both) ;; *) printf '无效机械臂编号：%s\n' "$arm_id" >&2; exit 2 ;; esac
if (( $# > 2 )) || { (( $# == 2 )) && [[ "$2" != --check ]]; }; then
    printf '用法：%s [1|2|both] [--check]\n' "$0" >&2
    exit 2
fi

for setup in /opt/ros/humble/setup.bash "$workspace/install/setup.bash"; do
    if [[ ! -f "$setup" ]]; then
        printf '找不到环境脚本：%s。请先安装 ROS 2 Humble 并构建工作区。\n' "$setup" >&2
        exit 1
    fi
    source "$setup"
done

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"
export ROS_LOG_DIR="$workspace/runtime_logs"
telemetry_dir="$workspace/telemetry_logs"

mkdir -p "$ROS_LOG_DIR" "$telemetry_dir"
motor_config="$workspace/src/motor_pcan/config/motor.yaml"
controller_package="$workspace/src/arm_controller"
controller_config="$controller_package/config/arm_controller.yaml"
controller_targets="$controller_package/config/arm_targets.yaml"
ros2 pkg prefix --share motor_pcan >/dev/null
ros2 pkg prefix --share arm_controller >/dev/null
ros2 pkg prefix --share arm_telemetry >/dev/null
ros2 pkg prefix --share arm_bringup >/dev/null
ros2 pkg prefix rmw_cyclonedds_cpp >/dev/null

arm1_can="${ARM1_CAN:-can1}"
arm2_can="${ARM2_CAN:-can0}"
case "$arm_id" in
    1) interfaces=("$arm1_can") ;;
    2) interfaces=("$arm2_can") ;;
    both) interfaces=("$arm1_can" "$arm2_can") ;;
esac
can_ready=true
for can_interface in "${interfaces[@]}"; do
    can_path="/sys/class/net/$can_interface"
    if [[ ! -r "$can_path/flags" || ! -r "$can_path/type" ]] ||
        [[ "$(cat "$can_path/type")" != 280 ]] ||
        ! (( $(cat "$can_path/flags") & 1 )); then
        printf 'CAN接口未就绪：%s\n' "$can_interface" >&2
        can_ready=false
    fi
done

printf 'DDS域 %s，机械臂 %s（CAN就绪=%s）\n' "$ROS_DOMAIN_ID" "$arm_id" "$can_ready"
printf '电机标定配置 %s\n' "$motor_config"
printf '控制器模式 %s\n' "$controller"
printf '控制器配置 %s\n关节与末端目标配置 %s\n' "$controller_config" "$controller_targets"
printf '独立覆盖参数：%s/src/arm_bringup/config/arm1.yaml、arm2.yaml\n' "$workspace"

bringup_args=(arm_bringup arms.launch.py "arm_id:=$arm_id" "controller:=$controller"
    "arm1_can:=$arm1_can" "arm2_can:=$arm2_can"
    "ros_domain_id:=$ROS_DOMAIN_ID" "log_dir:=$ROS_LOG_DIR" "output_dir:=$telemetry_dir")

if [[ "${check_only:-false}" == true ]]; then
    ros2 launch "${bringup_args[@]}" --show-args
    [[ "$can_ready" == true ]]
    exit
fi

if [[ "$can_ready" != true ]]; then
    printf 'CAN 接口 %s 不存在或未启用。请先检查 SocketCAN 配置。\n' "$can_interface" >&2
    exit 1
fi

exec ros2 launch "${bringup_args[@]}"
