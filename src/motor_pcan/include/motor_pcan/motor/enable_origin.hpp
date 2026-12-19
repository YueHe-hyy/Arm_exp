#pragma once
#include <array>
#include <atomic>
#include <cmath>
#include <mutex>
#include <optional>

namespace motor_control {
// Shared calibration switch for the single motor_node in this process.
inline std::atomic_bool enable_origin_capture_enabled{false};
// Capture once per normal enable handshake; a new enable session re-arms it.
// Internal lock allows each CAN axis callback to capture under its own axis lock.
class EnableOrigin {
public:
    inline static constexpr std::array<double,3> home_deg{135.0,-145.0,125.0};
    void begin() {
        std::lock_guard<std::mutex> lock(mutex_);
        raw_={};
        enable_origin_capture_enabled=true;
    }
    void cancel() {
        std::lock_guard<std::mutex> lock(mutex_);
        enable_origin_capture_enabled=false;
        raw_={};
    }
    bool capture(std::size_t axis,double raw) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!enable_origin_capture_enabled || axis>=3 || raw_[axis]) return false;
        raw_[axis]=raw;
        if (raw_[0] && raw_[1] && raw_[2]) {
            enable_origin_capture_enabled=false;
        }
        return true;
    }
    std::optional<std::array<double,3>> snapshot() const {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!raw_[0] || !raw_[1] || !raw_[2]) return std::nullopt;
        return std::array<double,3>{*raw_[0],*raw_[1],*raw_[2]};
    }
private:
    mutable std::mutex mutex_;
    std::array<std::optional<double>,3> raw_{};
};
inline std::array<double,3> jointPositionFromOrigin(const std::array<double,3>& raw,
    const std::array<double,3>& origin,const std::array<double,3>& slope,double coupling) {
    const double big_delta=(raw[0]-origin[0])*slope[0];
    return {EnableOrigin::home_deg[0]+big_delta,
        EnableOrigin::home_deg[1]+(raw[1]-origin[1])*slope[1]-coupling*big_delta,
        EnableOrigin::home_deg[2]+(raw[2]-origin[2])*slope[2]};
}
}
