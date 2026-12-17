#!/usr/bin/env python3
"""读取 can0 原始 CAN 帧，并按四台电机解码（无第三方依赖）。

用法:
    python3 read_can.py            # 读全部帧并解码
    python3 read_can.py 011 400    # 只看指定 CAN ID（十六进制）

CAN ID 对照（与 motor.yaml / DM_Motor.h / HTDW_Motor.c / AK_Motor.c 一致）:
    0x001  达妙大臂 控制
    0x011  达妙反馈（data[0]&0x0F: 1=大臂, 2=DM4310）
    0x004  高擎小臂 控制
    0x400  高擎反馈
    0x003  CubeMars 腕 控制+反馈
    0x002  DM4310 控制
"""
import socket
import struct
import sys
import time

IFACE = "can0"

# 各电机 MIT 编码范围（对应代码里的常量）
DM_BIG = {"name": "达妙大臂", "p": (-12.5, 12.5), "v": (-10.0, 10.0), "t": (-28.0, 28.0)}
DM4310 = {"name": "DM4310", "p": (-12.5, 12.5), "v": (-45.0, 45.0), "t": (-18.0, 18.0)}
AK = {"name": "CubeMars腕", "p": (-12.5, 12.5), "v": (-45.5, 45.5), "t": (-5.0, 5.0)}
HTDW_TORQUE_SCALE = 0.64  # M4438-30，来自 livelybot SDK motor_tqe_adj


def decode_mit(raw, bits, lo, hi):
    """把无符号协议值还原成物理量：raw/(2^bits-1)*(hi-lo)+lo"""
    return raw / float((1 << bits) - 1) * (hi - lo) + lo


def u16le(b0, b1):
    return b0 | (b1 << 8)


def s16le(b0, b1):
    v = b0 | (b1 << 8)
    return v - 0x10000 if v & 0x8000 else v


def decode_dm(cid, data, cfg):
    slave = data[0] & 0x0F
    state = (data[0] >> 4) & 0x0F
    pos_raw = (data[1] << 8) | data[2]
    vel_raw = ((data[3] & 0xFF) << 4) | (data[4] >> 4)
    tor_raw = ((data[4] & 0x0F) << 8) | data[5]
    pos = decode_mit(pos_raw, 16, cfg["p"][0], cfg["p"][1])
    vel = decode_mit(vel_raw, 12, cfg["v"][0], cfg["v"][1])
    tor = decode_mit(tor_raw, 12, cfg["t"][0], cfg["t"][1])
    return (f"{cfg['name']} slave={slave} state={state} "
            f"pos={pos:+.4f}rad vel={vel:+.4f}rad/s tor={tor:+.4f}N·m "
            f"MOS={data[6]}℃ coil={data[7]}℃")


def decode_htdw(cid, data):
    if len(data) < 8:
        return "高擎 非运动帧"
    if data[0] == 0x27 and data[1] == 0x01:
        pos = s16le(data[2], data[3]) / 10000.0
        vel = s16le(data[4], data[5]) / 4000.0
        tor = s16le(data[6], data[7]) / 100.0 * HTDW_TORQUE_SCALE
        return f"高擎 pos={pos:+.4f}turn vel={vel:+.4f}turn/s tor={tor:+.4f}N·m"
    return f"高擎 mode/fault frame: mode=0x{data[0]:02X} fault=0x{data[1]:02X}"


def decode_ak(cid, data):
    if data[0] != 0x03:
        return f"CubeMars 非运动帧 data0=0x{data[0]:02X}"
    pos_raw = (data[1] << 8) | data[2]
    vel_raw = ((data[3] & 0xFF) << 4) | (data[4] >> 4)
    tor_raw = ((data[4] & 0x0F) << 8) | data[5]
    pos = decode_mit(pos_raw, 16, AK["p"][0], AK["p"][1])
    vel = decode_mit(vel_raw, 12, AK["v"][0], AK["v"][1])
    tor = decode_mit(tor_raw, 12, AK["t"][0], AK["t"][1])
    return (f"CubeMars pos={pos:+.4f}rad vel={vel:+.4f}rad/s tor={tor:+.4f}N·m "
            f"temp={data[6] - 40}℃ fault=0x{data[7]:02X}")


def main():
    wanted = set(int(x, 16) for x in sys.argv[1:]) if len(sys.argv) > 1 else None

    sock = socket.socket(socket.AF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
    try:
        sock.bind((IFACE,))
    except OSError as e:
        print(f"打开 {IFACE} 失败: {e}", file=sys.stderr)
        print("先执行: sudo ip link set can0 up type can bitrate 1000000 restart-ms 100",
              file=sys.stderr)
        return 1

    print(f"监听 {IFACE} ... (Ctrl+C 退出)")
    try:
        while True:
            frame, _ = sock.recvfrom(16)
            raw_id, dlc = struct.unpack("=IB3x", frame[:8])
            ext = bool(raw_id & socket.CAN_EFF_FLAG)
            err = bool(raw_id & socket.CAN_ERR_FLAG)
            cid = raw_id & 0x1FFFFFFF
            data = frame[8:8 + dlc]
            if wanted is not None and cid not in wanted:
                continue

            ts = time.strftime("%H:%M:%S") + f".{int(time.time() * 1000) % 1000:03d}"
            hexdata = " ".join(f"{b:02X}" for b in data)
            print(f"[{ts}] id=0x{cid:03X}{' EXT' if ext else ''} dlc={dlc} data={hexdata}")

            if err:
                print(f"    └─ 错误帧 flags=0x{cid:08X}")
                continue
            if ext or cid not in (0x011, 0x400, 0x003):
                continue
            try:
                if cid == 0x011:
                    print("    └─ " + decode_dm(cid, data, DM_BIG if (data[0] & 0x0F) == 1 else DM4310))
                elif cid == 0x400:
                    print("    └─ " + decode_htdw(cid, data))
                elif cid == 0x003:
                    print("    └─ " + decode_ak(cid, data))
            except Exception as e:  # 解码异常不影响继续抓包
                print(f"    └─ 解码失败: {e}")
    except KeyboardInterrupt:
        pass
    finally:
        sock.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
