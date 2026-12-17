#pragma once

#include "arm_controller/arm_fsm.hpp"

namespace arm_controller
{
// 通过工厂创建状态，具体状态类留在各自的实现文件中。
std::unique_ptr<State> makeWaitFeedback();
std::unique_ptr<State> makeHold();
std::unique_ptr<State> makeMovingJoint();
std::unique_ptr<State> makeMovingCartesian();
std::unique_ptr<State> makeFault();

// 两种运动状态共用轨迹执行逻辑，子类提供各自的规划方法。
class MovingState : public State
{
public:
    void prepare(const StateInput& input) override;
    void exit() override;
    std::optional<Transition> checkTransitions(Event event, const StateInput& input) const override;
    std::optional<Reference> run(const StateInput& input) const override;
    bool inTrajectoryTail(const StateInput& input) const override;

private:
    virtual Trajectory plan(const StateInput& input) const = 0;
    std::size_t sampleIndex(const StateInput& input) const;
    Trajectory trajectory_;
};
}
