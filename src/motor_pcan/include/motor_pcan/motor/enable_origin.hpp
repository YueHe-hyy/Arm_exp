#pragma once
#include <array>
#include <cmath>
#include <mutex>
#include <optional>

namespace motor_control {
// Capture once per normal enable handshake; a new enable session re-arms it.
// Internal lock allows each CAN axis callback to capture under its own axis lock.
class EnableOrigin {
public:
    inline static constexpr std::array<double,3> home_deg{135.0,-145.0,125.0};
    void begin(double since=0.0) {
        std::lock_guard<std::mutex> lock(mutex_);
        raw_={};
        committed_=false;
        since_=since;
        armed_=true;
    }
    void cancel() {
        std::lock_guard<std::mutex> lock(mutex_);
        armed_=false;
        committed_=false;
        raw_={};
    }
    bool capture(std::size_t axis,double raw,double received_at=0.0) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!armed_ || axis>=3 || !std::isfinite(raw) || raw_[axis] ||
            !std::isfinite(received_at) || received_at<since_) return false;
        raw_[axis]=raw;
        if (raw_[0] && raw_[1] && raw_[2]) {
            committed_=true;
            armed_=false;
        }
        return true;
    }
    std::optional<std::array<double,3>> snapshot() const {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!committed_) return std::nullopt;
        return std::array<double,3>{*raw_[0],*raw_[1],*raw_[2]};
    }
private:
    mutable std::mutex mutex_;
    std::array<std::optional<double>,3> raw_{};
    bool armed_=false, committed_=false;
    double since_=0.0;
};
inline std::array<double,3> jointPositionFromOrigin(const std::array<double,3>& raw,
    const std::array<double,3>& origin,const std::array<double,3>& slope,double coupling) {
    const double big_delta=(raw[0]-origin[0])*slope[0];
    return {EnableOrigin::home_deg[0]+big_delta,
        EnableOrigin::home_deg[1]+(raw[1]-origin[1])*slope[1]-coupling*big_delta,
        EnableOrigin::home_deg[2]+(raw[2]-origin[2])*slope[2]};
}
}
