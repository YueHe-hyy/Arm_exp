#!/usr/bin/env python3
"""Arm1 gravity/dynamics collection. Requires an enabled arm in HOLD."""
import argparse
import csv
import math
import subprocess
import time
from datetime import datetime
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[1]
NODE = '/arm1/arm_controller_node'
BASE = (105., -105., 20.)
STAGES = ('static', 'single', 'coupled', 'validation')


def ros(*args):
    result = subprocess.run(['ros2', *args], text=True, capture_output=True, timeout=20)
    if result.returncode:
        raise RuntimeError(result.stdout + result.stderr)
    return result.stdout


def set_param(key, value):
    output = ros('param', 'set', NODE, key, str(float(value)))
    if 'Set parameter successful' not in output:
        raise RuntimeError(output)


def trigger(name):
    output = ros('service', 'call', NODE + '/' + name, 'std_srvs/srv/Trigger', '{}')
    print(output.strip(), flush=True)
    if 'success=True' not in output:
        raise RuntimeError('Service rejected: ' + output)


def wait(seconds):
    # Ctrl+C remains available during every hold.
    time.sleep(seconds)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--stage', choices=('all', *STAGES), default='all')
    parser.add_argument('--load-note', required=True, help='Actual end-effector mass and load changes')
    parser.add_argument('--continuous', action='store_true', help='Skip manual review between stages')
    args = parser.parse_args()
    folder = ROOT / 'telemetry_logs' / 'arm1' / ('protocol_' + datetime.now().strftime('%Y-%m-%d_%H-%M-%S'))
    folder.mkdir(parents=True)
    (folder / 'load_note.txt').write_text(args.load_note + '\n')
    snapshots = {}
    for node, filename in ((NODE, 'controller_parameters.yaml'), ('/arm1/motor_node', 'motor_parameters.yaml')):
        output = ros('param', 'dump', node)
        (folder / filename).write_text(output)
        tree = yaml.safe_load(output)
        snapshots[node] = next(iter(tree.values()))['ros__parameters']
    params = snapshots[NODE]

    def param(group, key):
        return params[group][key] if group in params else params[group + '.' + key]

    common_joint = tuple(float(param('joint_target', key)) for key in ('big_deg', 'small_deg', 'wrist_deg'))
    common_duration = float(param('joint_target', 'duration'))
    cart_keys = ('x', 'z', 'yaw_deg', 'approach_height', 'approach_duration', 'target_duration')
    common_cart = {key: float(param('cartesian_target', key)) for key in cart_keys}
    # Explicit model-derived return pose for independent Cartesian validation.
    phi = 0.
    x = z = 0.
    for angle, length in zip(BASE, (.320, .240, .122)):
        phi += math.radians(angle)
        x += length * math.cos(phi)
        z += length * math.sin(phi)
    return_cart = dict(common_cart, x=x, z=z, yaw_deg=sum(BASE))

    # Verify that all four telemetry streams exist in the latest recorder session.
    sessions = sorted((ROOT / 'telemetry_logs' / 'arm1').glob('20*'), key=lambda p: p.stat().st_mtime)
    if not sessions:
        raise RuntimeError('No arm1 telemetry recording found; start ./start.sh 1 first')
    session = sessions[-1]
    for name in ('joint_state.csv', 'joint_reference.csv', 'velocity_command.csv', 'motor_control.csv'):
        file = session / name
        if not file.exists() or time.time() - file.stat().st_mtime > 15:
            raise RuntimeError('Telemetry stream missing or stale: ' + str(file))
    (folder / 'recorder_session.txt').write_text(str(session) + '\n')
    print('Recorder:', session, '\nProtocol:', folder, flush=True)
    print('Common joint target:', common_joint, 'duration:', common_duration, flush=True)
    print('Common Cartesian target:', common_cart, '\nCartesian return:', return_cart, flush=True)
    print('Arm must already be enabled in HOLD. Ctrl+C requests idle; it is not an emergency stop.', flush=True)
    input('Confirm arm1 load, clearance and telemetry; press Enter to begin: ')
    with (folder / 'actions.csv').open('w', newline='') as file:
        writer = csv.writer(file)
        writer.writerow(('time_iso', 'unix_time', 'event', 'label', 'mode', 'target', 'duration_sec', 'hold_sec'))

        def record(event, label, mode, target, duration, hold):
            writer.writerow((datetime.now().astimezone().isoformat(), time.time(), event, label, mode, str(target), duration, hold))
            file.flush()

        def joint(label, q, duration=3., hold=3.):
            for key, value in zip(('big_deg', 'small_deg', 'wrist_deg'), q):
                set_param('joint_target.' + key, value)
            set_param('joint_target.duration', duration)
            print(label, q, 'move', duration, 'hold', hold, flush=True)
            record('request', label, 'joint', q, duration, hold)
            trigger('move_joint')
            record('accepted', label, 'joint', q, duration, hold)
            wait(duration + .25)
            record('reference_end_wait', label, 'joint', q, duration, hold)
            wait(hold)

        def cartesian(label, target):
            for key, value in target.items():
                set_param('cartesian_target.' + key, value)
            duration = target['approach_duration'] + target['target_duration']
            record('request', label, 'cartesian', target, duration, 3.)
            trigger('move_cartesian')
            record('accepted', label, 'cartesian', target, duration, 3.)
            wait(duration + .25 + 3.)

        try:
            for stage in STAGES:
                if args.stage not in ('all', stage):
                    continue
                if not args.continuous:
                    input('Review previous motion and clearance. Enter to start ' + stage + ': ')
                if stage == 'static':
                    points = [BASE, (90., -105., 20.), (120., -105., 20.),
                              (105., -120., 20.), (105., -90., 20.),
                              (105., -105., 0.), (105., -105., 40.)]
                    # Visit S7 twice as requested; the duplicate is a repeat-hold, not a new approach direction.
                    for direction, order in (('forward', range(7)), ('reverse', range(6, -1, -1))):
                        for i in order:
                            joint(f'S{i+1}_{direction}', points[i], 3., 8.)
                elif stage == 'single':
                    axes = [('big', (90., -105., 20.), (120., -105., 20.)),
                            ('small', (105., -120., 20.), (105., -90., 20.)),
                            ('wrist', (105., -105., 0.), (105., -105., 40.))]
                    for axis, a, b in axes:
                        joint('SETUP_single_' + axis, a)
                        for duration in (3., 2., 1.5):
                            for cycle in range(1, 4):
                                joint(f'FIT_single_{axis}_{duration}s_{cycle}_out', b, duration)
                                joint(f'FIT_single_{axis}_{duration}s_{cycle}_back', a, duration)
                elif stage == 'coupled':
                    groups = [('same', (95., -115., 20.), (115., -95., 20.)),
                              ('opposite', (95., -95., 20.), (115., -115., 20.)),
                              ('three', (95., -115., 5.), (115., -95., 35.))]
                    for name, a, b in groups:
                        joint('SETUP_coupled_' + name, a)
                        for duration in (3., 2.):
                            for cycle in range(1, 3):
                                joint(f'FIT_coupled_{name}_{duration}s_{cycle}_out', b, duration)
                                joint(f'FIT_coupled_{name}_{duration}s_{cycle}_back', a, duration)
                else:
                    a, b = (100., -110., 10.), (110., -100., 30.)
                    joint('SETUP_validation', a)
                    for cycle in range(1, 3):
                        joint(f'VALID_independent_{cycle}_out', b, 2.5)
                        joint(f'VALID_independent_{cycle}_back', a, 2.5)
                    joint('SETUP_common_validation', BASE)
                    for cycle in range(1, 3):
                        joint(f'VALID_common_joint_{cycle}_out', common_joint, common_duration)
                        joint(f'VALID_common_joint_{cycle}_back', BASE, common_duration)
                    for cycle in range(1, 3):
                        cartesian(f'VALID_common_cartesian_{cycle}_out', common_cart)
                        cartesian(f'VALID_common_cartesian_{cycle}_back', return_cart)
            record('complete', args.stage, '', '', '', '')
        except (KeyboardInterrupt, Exception) as error:
            record('interrupted', str(error), '', '', '', '')
            try:
                trigger('idle')
            except Exception as idle_error:
                print('Idle request failed:', idle_error, flush=True)
            raise
        finally:
            # Restore only the motion targets changed by this script.
            try:
                for key, value in zip(('big_deg', 'small_deg', 'wrist_deg'), common_joint):
                    set_param('joint_target.' + key, value)
                set_param('joint_target.duration', common_duration)
                for key, value in common_cart.items():
                    set_param('cartesian_target.' + key, value)
            except Exception as restore_error:
                print('Target restoration failed:', restore_error, flush=True)
    print('Finished. Keep the arm supported before disabling; stop start.sh normally to finish recording.', flush=True)


if __name__ == '__main__':
    main()
