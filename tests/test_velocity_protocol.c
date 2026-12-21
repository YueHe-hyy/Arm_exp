#include "motor_pcan/motor/AK_Motor.h"
#include "motor_pcan/motor/HTDW_Motor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static uint32_t saved_id;static uint8_t saved[8];static unsigned sends;
static bool capture(void* ctx,uint32_t id,const uint8_t* bytes,uint8_t n){(void)ctx;assert(n<=8);saved_id=id;memcpy(saved,bytes,n);++sends;return true;}
static float decode(unsigned x,float lo,float hi,unsigned bits){return x*(hi-lo)/((1U<<bits)-1U)+lo;}
int main(void){
 AKMotor ak;AKMotor_Init(&ak,3);ak.send=capture;
 assert(AKMotor_TransmitVelocityGravity(&ak,1.25f,.2f,.3f));assert(saved_id==3);
 unsigned v=((unsigned)saved[2]<<4)|(saved[3]>>4);
 unsigned kp=((saved[3]&15U)<<8)|saved[4];unsigned kd=((unsigned)saved[5]<<4)|(saved[6]>>4);
 unsigned tq=((saved[6]&15U)<<8)|saved[7];assert(kp==0);
 assert(fabsf(decode(v,-45.5f,45.5f,12)-1.25f)<.023f);
 assert(fabsf(decode(kd,0,5,12)-.2f)<.002f);
 assert(fabsf(decode(tq,-5,5,12)-.3f)<.003f);
 unsigned before=sends;assert(!AKMotor_TransmitVelocityGravity(&ak,0,6.0f,0));assert(sends==before);
 assert(AKMotor_TransmitTorque(&ak,0));assert((((unsigned)saved[5]<<4)|(saved[6]>>4))==0);
 HTDWMotor small;HTDWMotor_Init(&small,4,HTDW_MOTOR_M4530_02);small.send=capture;
 assert(HTDWMotor_TransmitVelocityGravity(&small,.1f,.25f,1.0f,.5f));assert(saved_id==0x10004);
 unsigned sv=saved[2]|((saved[3]&15U)<<8),st=(saved[3]>>4)|((unsigned)saved[4]<<4);
 unsigned skp=saved[5]|((saved[6]&15U)<<8),skd=(saved[6]>>4)|((unsigned)saved[7]<<4);
 assert(sv==2304 && skp==2048);
 assert(fabsf((st*20.0f/4096.0f-10.0f)*.62f-.5f)<.004f);
 assert(fabsf((skd*200.0f/4096.0f-100.0f)*.62f-1.0f)<.032f);
 before=sends;assert(!HTDWMotor_TransmitVelocityGravity(&small,0,0,-1,0));assert(sends==before);
 assert(HTDWMotor_TransmitVelocityGravity(&small,.1f,0,0,.5f));
 sv=saved[2]|((saved[3]&15U)<<8);skd=(saved[6]>>4)|((unsigned)saved[7]<<4);
 skp=saved[5]|((saved[6]&15U)<<8);st=(saved[3]>>4)|((unsigned)saved[4]<<4);
 assert(sv==2048 && skp==2048 && skd==2048);
 assert(fabsf((st*20.0f/4096.0f-10.0f)*.62f-.5f)<.004f);
 puts("AK/HTDW MIT packing and invalid-input tests passed");
}
