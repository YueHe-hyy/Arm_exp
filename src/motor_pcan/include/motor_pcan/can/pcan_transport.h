#pragma once

#include <chrono>
#include <cstdint>
#include <mutex>
#include <string>

struct CanFrame {
  uint32_t id{};
  bool extended{};
  uint8_t length{};
  uint8_t data[8]{};
};

// 单路 CAN 传输。本工程只用一路 SocketCAN 接口（如 can0）挂三台电机，
// 由同一个接收线程按 CAN ID 分发回包，因此类名沿用历史 PcanTransport，
// 实现已改为 Linux 原生 SocketCAN。
class PcanTransport {
public:
  // 通道状态：Uninitialized 表示 socket 未打开/已断开，等待重连。
  enum class State { Uninitialized, Running, BusOff };
  enum class ReadResult { frame, ignored, empty, overrun, error };

  explicit PcanTransport(std::string interface);
  ~PcanTransport();

  // 只负责发送，不做故障判断。
  uint32_t write(uint32_t id, const uint8_t *data, uint8_t length);
  // 只负责接收。错误帧映射为 error，接收溢出映射为 overrun。
  ReadResult read(CanFrame &frame, uint32_t &status);
  // 阻塞等待接口可读（事件驱动），最多 timeout_ms 毫秒。
  bool wait_readable(int timeout_ms);
  // 集中处理故障：socket 断开时退避重连。
  uint32_t maintain();
  State state() const;

private:
  std::string interface_;
  State state_{State::Uninitialized};
  bool bus_off_{false};
  std::chrono::steady_clock::time_point last_reconnect_{};
  int sock_{-1};
  mutable std::mutex mutex_;

  int initialize();
  void shutdown();
};
