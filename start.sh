#!/usr/bin/env bash
# 启动 motor_pcan、arm_controller 和 arm_telemetry。
set -e
set -o pipefail

workspace="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$workspace"

case "${1:-}" in
    "") ;;
    --check) check_only=true ;;
    -h|--help)
        printf '用法：%s [--check]\n' "$0"
        printf '%s\n' 'ROS_DOMAIN_ID=10 可指定 DDS 域，SHOW_PLOT=false 可关闭绘图窗口。'
        exit 0 ;;
    *) printf '未知参数：%s\n' "$1" >&2; exit 2 ;;
esac

for setup in /opt/ros/humble/setup.bash "${ARM_INSTALL_PREFIX:-$workspace/install_velocity}/setup.bash"; do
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
show_plot="${SHOW_PLOT:-}"
if [[ -z "$show_plot" ]]; then
    show_plot=false
    if [[ -n "${DISPLAY:-}" ]]; then
        show_plot=true
    fi
fi

mkdir -p "$ROS_LOG_DIR" "$telemetry_dir"
motor_config="$workspace/src/motor_pcan/config/motor.yaml"
motor_launch="$workspace/src/motor_pcan/launch/motor.launch.py"
controller_package="$workspace/src/arm_controller"
controller_config="$controller_package/config/arm_controller.yaml"
controller_targets="$controller_package/config/arm_targets.yaml"
ros2 pkg prefix --share motor_pcan >/dev/null
ros2 pkg prefix --share arm_controller >/dev/null
ros2 pkg prefix --share arm_telemetry >/dev/null
ros2 pkg prefix rmw_cyclonedds_cpp >/dev/null

can_interface="$(/usr/bin/python3 - "$motor_config" <<'PY'
import sys
import yaml
with open(sys.argv[1], encoding="utf-8") as config:
    params = yaml.safe_load(config)["motor_node"]["ros__parameters"]
print(params.get("can_interface", "can0"))
PY
)"
can_path="/sys/class/net/$can_interface"
if [[ -r "$can_path/flags" && -r "$can_path/type" ]] &&
    [[ "$(cat "$can_path/type")" == 280 ]] &&
    (( $(cat "$can_path/flags") & 1 )); then
    can_ready=true
else
    can_ready=false
fi

printf 'DDS 域 %s，SocketCAN %s（UP=%s），绘图窗口=%s\n' \
    "$ROS_DOMAIN_ID" "$can_interface" "$can_ready" "$show_plot"
printf '电机标定配置 %s\n' "$motor_config"
printf '控制器配置 %s\n关节与末端目标配置 %s\n' "$controller_config" "$controller_targets"

motor_args=("$motor_launch" "params_file:=$motor_config"
    "ros_domain_id:=$ROS_DOMAIN_ID" "log_dir:=$ROS_LOG_DIR")
controller_args=("$controller_package/launch/arm_controller.launch.py"
    "params_file:=$controller_config" "targets_file:=$controller_targets"
    "log_dir:=$ROS_LOG_DIR")
telemetry_args=(arm_telemetry arm_telemetry.launch.py "output_dir:=$telemetry_dir" "show_plot:=$show_plot")

if [[ "${check_only:-false}" == true ]]; then
    ros2 launch "${motor_args[@]}" --show-args
    ros2 launch "${controller_args[@]}" --show-args
    ros2 launch "${telemetry_args[@]}" --show-args
    [[ "$can_ready" == true ]]
    exit
fi

if [[ "$can_ready" != true ]]; then
    printf 'CAN 接口 %s 不存在或未启用。请先检查 SocketCAN 配置。\n' "$can_interface" >&2
    exit 1
fi

pids=()
cleanup() {
    if (( ${#pids[@]} )); then
        kill -TERM "${pids[@]}" 2>/dev/null || true
        wait "${pids[@]}" 2>/dev/null || true
    fi
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

launch_group() {
    ros2 launch "$@" &
    pids+=("$!")
}
launch_group "${motor_args[@]}"
launch_group "${controller_args[@]}"
launch_group "${telemetry_args[@]}"

status=0
wait -n "${pids[@]}" || status=$?
printf '有启动进程退出（状态 %s），正在关闭其余进程。\n' "$status"
exit "$status"
