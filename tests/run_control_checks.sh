#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
check_dir="$(mktemp -d)"
trap 'rm -rf -- "$check_dir"' EXIT
mapfile -t core < <(find "$root/src/arm_controller/src/fsm" -name '*.cpp' -print)
g++ -std=c++17 -Wall -Wextra -I/usr/include/eigen3 -I"$root/src/arm_controller/include" -I"$root/src/arm_pd_controller/include" -I"$root/src/arm_dynamics_controller/include" -I"$root/src/motor_pcan/include"     "$root/tests/test_velocity_control.cpp" "$root/src/arm_controller/src/control/control_math.cpp" "$root/src/arm_controller/src/control/controller_dispatch.cpp" "${core[@]}" -o "$check_dir/control"
g++ -std=c++17 -Wall -Wextra -I/usr/include/eigen3 -I"$root/src/arm_controller/include" -I"$root/src/arm_pd_controller/include" -I"$root/src/arm_dynamics_controller/include" -I"$root/src/motor_pcan/include" \
    "$root/tests/test_dynamics_control.cpp" "$root/src/arm_controller/src/control/control_math.cpp" "$root/src/arm_controller/src/control/controller_dispatch.cpp" "${core[@]}" -o "$check_dir/dynamics"
"$check_dir/dynamics"
"$check_dir/control"
cc -std=c11 -Wall -Wextra -I"$root/src/motor_pcan/include" "$root/tests/test_velocity_protocol.c"     "$root/src/motor_pcan/src/motor/AK_Motor.c" "$root/src/motor_pcan/src/motor/HTDW_Motor.c" -lm -o "$check_dir/protocol"
"$check_dir/protocol"
cc -std=c11 -Wall -Wextra -I"$root/src/motor_pcan/include" -c "$root/src/motor_pcan/src/motor/PID.c" -o "$check_dir/pid.o"
cc -std=c11 -Wall -Wextra -I"$root/src/motor_pcan/include" -c "$root/src/motor_pcan/src/motor/DJI_Motor.c" -o "$check_dir/dji_motor.o"
g++ -std=c++17 -Wall -Wextra -I"$root/src/motor_pcan/include" "$root/tests/test_dji_position.cpp" "$check_dir/pid.o" "$check_dir/dji_motor.o" -lm -o "$check_dir/dji"
"$check_dir/dji"
python3 "$root/tests/test_recording.py"
python3 "$root/tests/test_plot_process.py"
python3 "$root/tests/test_two_arm_launch.py" bash
python3 "$root/tests/test_feedback_timing.py"
python3 "$root/tests/test_motor_command_modes.py"
g++ -std=c++17 -Wall -Wextra -pthread -I"$root/src/motor_pcan/include" "$root/tests/test_enable_origin.cpp" -o "$check_dir/origin"
"$check_dir/origin"
