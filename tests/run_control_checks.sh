#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
check_dir="$(mktemp -d)"
trap 'rm -rf -- "$check_dir"' EXIT
mapfile -t core < <(find "$root/src/arm_controller/src/fsm" -name '*.cpp' -print)
g++ -std=c++17 -Wall -Wextra -I/usr/include/eigen3 -I"$root/src/arm_controller/include" -I"$root/src/motor_pcan/include"     "$root/tests/test_velocity_control.cpp" "$root/src/arm_controller/src/control/control_math.cpp" "${core[@]}" -o "$check_dir/control"
"$check_dir/control"
cc -std=c11 -Wall -Wextra -I"$root/src/motor_pcan/include" "$root/tests/test_velocity_protocol.c"     "$root/src/motor_pcan/src/motor/AK_Motor.c" "$root/src/motor_pcan/src/motor/HTDW_Motor.c" -lm -o "$check_dir/protocol"
"$check_dir/protocol"
python3 "$root/tests/test_recording.py"
