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
    settings.position_kd=0;
    settings.speed_ki=0;
    settings.speed_kd=0;
    settings.max_speed_rpm=10;
    settings.max_current_raw=1000;
    Axis axis(settings);
    assert(!axis.move(10,0));
    assert(axis.active()); // Starts with target 0; never copy a measured target.
    assert(axis.update(0,.002)==0);
    assert(axis.active()); // Awaiting feedback is not a move or an automatic homing.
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
    Axis startup(settings);
    uint8_t stationary[8]{0,100,0,0,0,0,25,0};
    assert(startup.receive(0x205,stationary,8,0));
    assert(startup.active() && startup.update(.005,.005)==0);
    stationary[0]=3; stationary[1]=132; // 900 counts: a displacement without move.
    assert(startup.receive(0x205,stationary,8,.01));
    assert(startup.update(.01,.005)<0); // Restore the unchanged zero target.
    assert(startup.move(1,.01));
    assert(startup.update(.015,.005)>0); // move changes the target to1deg.
    startup.stop();
    assert(startup.receive(0x205,stationary,8,.02));
    assert(!startup.active()); // Feedback must not silently undo a deliberate disable.
    Axis::Settings timed;
    timed.position_kp=100; timed.position_kd=0;
    timed.speed_kp=1; timed.speed_ki=.5; timed.speed_kd=0;
    Axis at5ms(timed),at2ms(timed);
    assert(at5ms.receive(0x205,stationary,8,0) && at5ms.move(1,0));
    assert(at2ms.receive(0x205,stationary,8,0) && at2ms.move(1,0));
    assert(at5ms.update(.005,.005)==125);
    assert(at2ms.update(.002,.002)==110); // Ki uses the same10ms base at either cadence.
    std::cout<<"M2006 feedback, wrap, position cascade, limits, idle and timeout checks passed\n";
}
