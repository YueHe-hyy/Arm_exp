#include "motor_pcan/can/pcan_transport.h"

#include <rclcpp/logging.hpp>

#include <linux/can.h>
#include <linux/can/error.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>

namespace {
constexpr auto kReconnectInterval = std::chrono::seconds(1);

rclcpp::Logger can_logger() { return rclcpp::get_logger("motor_node.can"); }
}  // namespace

PcanTransport::PcanTransport(std::string interface) : interface_(std::move(interface)) {
  if (initialize() != 0) {
    throw std::runtime_error("SocketCAN setup failed for interface " + interface_);
  }
  state_ = State::Running;
}

PcanTransport::~PcanTransport() { shutdown(); }

int PcanTransport::initialize() {
  sock_ = ::socket(PF_CAN, SOCK_RAW, CAN_RAW);
  if (sock_ < 0) {
    RCLCPP_ERROR(can_logger(), "socket(PF_CAN, SOCK_RAW) failed: %s", std::strerror(errno));
    return errno;
  }

  struct ifreq ifr{};
  std::strncpy(ifr.ifr_name, interface_.c_str(), IFNAMSIZ - 1);
  if (::ioctl(sock_, SIOCGIFINDEX, &ifr) < 0) {
    RCLCPP_ERROR(can_logger(), "ioctl(SIOCGIFINDEX) for %s failed: %s",
                 interface_.c_str(), std::strerror(errno));
    ::close(sock_);
    sock_ = -1;
    return errno;
  }

  struct sockaddr_can addr{};
  addr.can_family = AF_CAN;
  addr.can_ifindex = ifr.ifr_ifindex;
  if (::bind(sock_, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
    RCLCPP_ERROR(can_logger(), "bind() for %s failed: %s",
                 interface_.c_str(), std::strerror(errno));
    ::close(sock_);
    sock_ = -1;
    return errno;
  }

  return 0;
}

void PcanTransport::shutdown() {
  if (sock_ >= 0) {
    ::close(sock_);
    sock_ = -1;
  }
  state_ = State::Uninitialized;
}

uint32_t PcanTransport::write(uint32_t id, const uint8_t *data, uint8_t length) {
  if (!data || length > 8 || id > CAN_EFF_MASK) {
    return EINVAL;
  }
  struct can_frame frame{};
  frame.can_id = (id > 0x7FFU) ? (id | CAN_EFF_FLAG) : id;
  frame.can_dlc = length;
  std::copy_n(data, length, frame.data);
  const ssize_t n = ::write(sock_, &frame, sizeof(frame));
  if (n < 0) {
    return static_cast<uint32_t>(errno);
  }
  if (n != static_cast<ssize_t>(sizeof(frame))) {
    return EIO;
  }
  return 0;
}

PcanTransport::ReadResult PcanTransport::read(CanFrame &frame, uint32_t &status) {
  struct can_frame cframe{};
  const ssize_t n = ::read(sock_, &cframe, sizeof(cframe));
  if (n < 0) {
    if (errno == EAGAIN || errno == EWOULDBLOCK) {
      return ReadResult::empty;
    }
    status = static_cast<uint32_t>(errno);
    return ReadResult::error;
  }
  if (n != static_cast<ssize_t>(sizeof(cframe))) {
    status = EIO;
    return ReadResult::error;
  }

  if (cframe.can_id & CAN_ERR_FLAG) {
    status = cframe.can_id & CAN_ERR_MASK;
    if (cframe.can_id & CAN_ERR_BUSOFF) {
      if (!bus_off_) {
        bus_off_ = true;
        RCLCPP_WARN(can_logger(), "SocketCAN %s entered Bus-Off", interface_.c_str());
      }
      return ReadResult::error;
    }
    return ReadResult::overrun;
  }

  const bool extended = (cframe.can_id & CAN_EFF_FLAG) != 0;
  frame.id = cframe.can_id & (extended ? CAN_EFF_MASK : CAN_SFF_MASK);
  frame.extended = extended;
  frame.length = cframe.can_dlc;
  std::copy_n(cframe.data, cframe.can_dlc, frame.data);

  if (bus_off_) {
    bus_off_ = false;
    RCLCPP_INFO(can_logger(), "SocketCAN %s recovered from Bus-Off", interface_.c_str());
  }
  return ReadResult::frame;
}

bool PcanTransport::wait_readable(int timeout_ms) {
  struct pollfd pfd{};
  pfd.fd = sock_;
  pfd.events = POLLIN;
  return ::poll(&pfd, 1, timeout_ms) > 0;
}

uint32_t PcanTransport::maintain() {
  std::lock_guard<std::mutex> lock(mutex_);
  if (sock_ >= 0) {
    state_ = State::Running;
    return 0;
  }

  const auto now = std::chrono::steady_clock::now();
  if (now - last_reconnect_ < kReconnectInterval) {
    return static_cast<uint32_t>(ENETDOWN);
  }
  last_reconnect_ = now;
  if (initialize() == 0) {
    state_ = State::Running;
    RCLCPP_INFO(can_logger(), "SocketCAN %s reconnected", interface_.c_str());
    return 0;
  }
  return static_cast<uint32_t>(ENETDOWN);
}

PcanTransport::State PcanTransport::state() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return state_;
}
