#!/usr/bin/env bash
# 加载 ROS 环境，使能关节电机，并将底部 DM4310 的位置目标设为相对零位。
set -e

workspace="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

case "${1:-}" in
    -h|--help)
        printf '%s\n' '用法：./enable_and_lock_base.sh [1|2]（默认2）' \
            '需要 motor_node 已运行。底部目标为相对 0°，Kp=40，Kd=4。' \
            '可用 ROS_DOMAIN_ID 指定与 motor_node 相同的 DDS 域。'
        exit 0
        ;;
    ""|1|2)
        ;;
    *)
        printf '未知参数：%s\n' "$1" >&2
        exit 2
        ;;
esac

for setup in /opt/ros/humble/setup.bash "$workspace/install/setup.bash"; do
    if [[ ! -f "$setup" ]]; then
        printf '找不到环境脚本：%s\n' "$setup" >&2
        exit 1
    fi
    source "$setup"
done

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"

call_service() {
    local service="$1"
    local service_type="$2"
    local request="$3"
    local output status

    if output="$(timeout 10s ros2 service call "$service" "$service_type" "$request" 2>&1)"; then
        printf '%s\n' "$output"
        if [[ "$output" == *'Response(success=True,'* ]]; then
            return 0
        fi
        printf '%s 未返回成功，脚本已停止。\n' "$service" >&2
    else
        status=$?
        printf '%s\n' "$output" >&2
        printf '%s 未取得有效回执（退出码 %s），请核对电机状态。\n' "$service" "$status" >&2
    fi
    return 1
}

arm_id="${1:-${ARM_ID:-2}}"
case "$arm_id" in 1|2) ;; *) echo '请选择单臂编号1或2' >&2; exit 2 ;; esac
call_service "/arm${arm_id}/motor_node/enable" std_srvs/srv/Trigger '{}'
call_service "/arm${arm_id}/motor_node/dm4310/move" motor_pcan/srv/Dm4310Move \
    '{target_deg: 0.0, override_gains: true, kp: 40.0, kd: 4.0}'

printf '%s\n' '使能成功，底部 DM4310 已接受相对 0° 的位置目标。'
