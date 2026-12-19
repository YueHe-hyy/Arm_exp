#include "motor_pcan/motor/dji_position.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
using Axis=motor_control::DjiPositionAxis;
int main() {
    Axis::Settings settings;
    settings.position_kp=4;
    settings.speed_kp=30;
    Axis axis(settings);
    assert(!axis.move(10,0));
    assert(axis.update(0,.002)==0);
    uint8_t data[8]{0x1f,0xfe,0xff,0xdc,0,0,30,0};
    assert(!axis.receive(0x204,data,8,0));
    assert(!axis.receive(0x205,data,7,0));
    assert(axis.receive(0x205,data,8,0));
    assert(axis.position_deg()==0 && axis.speed_rpm()==-1);
    data[0]=0; data[1]=2; data[2]=0; data[3]=0;
    assert(axis.receive(0x205,data,8,.002));
    assert(std::abs(axis.position_deg()-4*360.0/(36*8192))<1e-8);
    data[0]=0x1f; data[1]=0xfe;
    assert(axis.receive(0x205,data,8,.004));
    assert(std::abs(axis.position_deg())<1e-12);
    assert(!axis.move(std::numeric_limits<double>::quiet_NaN(),.004));
    assert(!axis.move(361,.004));
    assert(axis.move(1,.004));
    assert(axis.update(.006,.002)==120);
    assert(axis.move(-100,.006));
    assert(axis.update(.008,.002)==-300);
    auto frame=Axis::pack(-300);
    assert(frame[0]==0xfe && frame[1]==0xd4);
    for(int i=2;i<8;++i) assert(frame[i]==0);
    axis.stop();
    assert(axis.update(.01,.002)==0 && !axis.active());
    assert(axis.move(1,.01));
    assert(axis.update(.011,.1)==0 && !axis.active());
    assert(!axis.move(1,.2));
    assert(axis.update(.2,.002)==0);
    assert(axis.receive(0x205,data,8,.21));
    assert(!axis.move(1,.21));
    settings.max_current_raw=10001;
    bool rejected=false;
    try { Axis invalid(settings); } catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
    settings.max_current_raw=50;
    Axis limited(settings);
    assert(limited.receive(0x205,data,8,0) && limited.move(100,0));
    assert(limited.update(.002,.002)==50);
    std::cout<<"M2006 feedback, wrap, position cascade, limits, idle and timeout checks passed\n";
}
