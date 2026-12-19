#include "motor_pcan/motor/enable_origin.hpp"
#include <cassert>
#include <iostream>
#include <limits>

int main() {
    motor_control::EnableOrigin origin;
    assert(!origin.capture(0,99)); // Feedback before enable is not a calibration.
    assert(!origin.snapshot());
    origin.begin();
    assert(!origin.capture(0,std::numeric_limits<double>::quiet_NaN()));
    assert(origin.capture(2,-1.2)); // Axis arrival order is independent.
    assert(origin.capture(1,.0041));
    assert(!origin.capture(1,.0140)); // First sample wins; never follow later feedback.
    assert(!origin.snapshot());
    assert(origin.capture(0,2.4119));
    const auto reference=*origin.snapshot();
    assert(reference[1]==.0041 && reference[2]==-1.2);
    const std::array<double,3> slopes{135/2.397,-145/.511,-125/2.289};
    auto home=motor_control::jointPositionFromOrigin(reference,reference,slopes,.7948);
    assert(home[0]==135 && home[1]==-145 && home[2]==125);
    std::array<double,3> raw{
        reference[0]-15/slopes[0],
        reference[1]+(25-.7948*15)/slopes[1],
        reference[2]-125/slopes[2]};
    auto moved=motor_control::jointPositionFromOrigin(raw,reference,slopes,.7948);
    assert(std::abs(moved[0]-120)<1e-10);
    assert(std::abs(moved[1]+120)<1e-10);
    assert(std::abs(moved[2])<1e-10);
    origin.cancel();
    assert(!origin.snapshot());
    origin.begin(10);
    assert(!origin.capture(0,99,9.9)); // Received before the new session, even if parsed later.
    assert(origin.capture(0,raw[0],10) && origin.capture(1,raw[1],10) && origin.capture(2,raw[2],10));
    assert(*origin.snapshot()==raw); // A new enable takes new origins at the known home pose.
    origin.begin(20); // Calling enable again also recalibrates without an intervening disable.
    assert(!origin.snapshot());
    assert(origin.capture(0,7,20) && origin.capture(1,8,20) && origin.capture(2,9,20));
    assert((*origin.snapshot())[0]==7);
    motor_control::EnableOrigin failed;
    failed.begin();
    assert(failed.capture(0,1));
    failed.cancel();
    assert(!failed.capture(1,2) && !failed.snapshot());
    failed.begin();
    assert(failed.capture(0,3) && failed.capture(1,4) && failed.capture(2,5));
    assert((*failed.snapshot())[0]==3); // No partial origin from the failed attempt.
    std::cout<<"Enable-origin first-frame capture, completeness, retry, new sessions and coupled mapping passed\n";
}
