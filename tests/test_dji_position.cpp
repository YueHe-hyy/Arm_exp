#include "motor_pcan/motor/DJI_Motor.h"
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>
struct Saved { unsigned sends=0; uint16_t id=0; uint8_t data[8]{}; };
static bool capture(void* context,uint16_t id,const uint8_t* data,uint8_t length) {
    auto& saved=*static_cast<Saved*>(context);
    assert(length==8); ++saved.sends; saved.id=id; std::memcpy(saved.data,data,8); return true;
}
// Test fixture only; production initializes the same C fields directly in timer.cpp.
static DJIMotor make_test_motor(uint16_t period) {
    DJIMotor motor{};
    DJI_Motor_Init(&motor,DJI_MOTOR_TYPE_2006,5);
    motor.PID.PosPID={}; motor.PID.SpeedPID={};
    motor.PID.PosPID.Kp=4; motor.PID.PosPID.LimitOutput=10;
    motor.PID.SpeedPID.Kp=30; motor.PID.SpeedPID.LimitOutput=1000;
    motor.PID.PosPID.flag.BasePeriodMs=motor.PID.SpeedPID.flag.BasePeriodMs=10;
    motor.PID.PosPID.flag.ActualPeriodMs=motor.PID.SpeedPID.flag.ActualPeriodMs=period;
    motor.Motor.mode=MOTOR_POSITION;
    return motor;
}
int main() {
    DJIMotor motor=make_test_motor(5);
    assert(motor.Motor.ID==5 && motor.Type==DJI_MOTOR_TYPE_2006);
    assert(motor.Motor.mode==MOTOR_POSITION && motor.Motor.PosTar==0);
    DJIMotor_Control_Update(&motor);
    assert(motor.Motor.CurTar==0 && motor.Motor.mode==MOTOR_POSITION);
    uint8_t data[8]{0x1f,0xfe,0xff,0xdc,0,0,30,0};
    Process_DJI_Frame(0x204,false,data,8,&motor);
    Process_DJI_Frame(0x205,false,data,7,&motor);
    Process_DJI_Frame(0x205,true,data,8,&motor);
    assert(motor.Motor.data.rx_count==0);
    Process_DJI_Frame(0x205,false,data,8,&motor);
    assert(motor.Motor.PosMea==0 && motor.Motor.SpeedMea==-1);
    data[0]=0; data[1]=2; data[2]=0; data[3]=0;
    Process_DJI_Frame(0x205,false,data,8,&motor);
    assert(std::abs(motor.Motor.PosMea-4*360.0/(36*8192))<1e-8);
    data[0]=0x1f; data[1]=0xfe;
    Process_DJI_Frame(0x205,false,data,8,&motor);
    assert(std::abs(motor.Motor.PosMea)<1e-8);
    motor.Motor.PosTar=1;
    DJIMotor_Control_Update(&motor);
    assert(motor.Motor.CurTar==120);
    motor.Motor.PosTar=-100;
    DJIMotor_Control_Update(&motor);
    assert(motor.Motor.SpeedTar==-10 && motor.Motor.CurTar==-300);
    Saved saved;
    assert(DJI_Can_Set(DJI_CAN_MOTOR_GROUP_5_8,capture,&saved,-300,0,0,0));
    assert(saved.id==0x1ff && saved.sends==1 && saved.data[0]==0xfe && saved.data[1]==0xd4);
    for(int i=2;i<8;++i) assert(saved.data[i]==0);
    motor.Motor.mode=MOTOR_IDLE;
    DJIMotor_Control_Update(&motor);
    assert(motor.Motor.CurTar==0);
    motor.Motor.mode=MOTOR_POSITION;
    motor.Motor.PosTar=0;
    data[0]=3; data[1]=132;
    Process_DJI_Frame(0x205,false,data,8,&motor);
    DJIMotor_Control_Update(&motor);
    assert(motor.Motor.CurTar<0); // Hold startup zero after disturbance, without move.
    motor.PID.SpeedPID.LimitOutput=50;
    DJIMotor_Control_Update(&motor);
    assert(std::abs(motor.Motor.CurTar)<=50);
    DJIMotor at5=make_test_motor(5),at2=make_test_motor(2);
    for (auto* m : {&at5,&at2}) {
        m->PID.PosPID.Kp=100; m->PID.PosPID.LimitOutput=100;
        m->PID.SpeedPID.Kp=1; m->PID.SpeedPID.Ki=.5; m->PID.SpeedPID.LimitIntegral=2000;
    }
    Process_DJI_Frame(0x205,false,data,8,&at5);
    Process_DJI_Frame(0x205,false,data,8,&at2);
    at5.Motor.PosTar=at2.Motor.PosTar=1;
    DJIMotor_Control_Update(&at5); DJIMotor_Control_Update(&at2);
    assert(at5.Motor.CurTar==125 && at2.Motor.CurTar==110);
    for(int i=0;i<1001;++i) DJIMotor_Control_Update(&at5);
    assert(at5.Motor.CurTar==0); // Reference driver stops output on missing feedback.
    std::cout<<"Direct DJI C driver: feedback, wrap, startup hold, PID, packing, limits and period checks passed\n";
}
