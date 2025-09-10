/***************************************************************************/
// File			  [track.h]
// Author		  [Erik Kuo]
// Synopsis		[Code used for tracking]
// Functions  [MotorWriting, MotorInverter, tracking]
// Modify		  [2020/03/27 Erik Kuo]
/***************************************************************************/
#ifndef TRACK_H_INCLUDED
#define TRACK_H_INCLUDED

#include "variables.h"
#include "bluetooth.h"

// Write the voltage to motor.
void MotorWriting(double vL, double vR)
{
  digitalWrite(STBY, HIGH);
  if (vL>=0)
  {
    digitalWrite(LIN1, LOW);
    digitalWrite(LIN2, HIGH);
    if(vL>255) vL=255;
    analogWrite(PWML, vL);
  }

  else if (vL<0)
  {
    digitalWrite(LIN1, HIGH);
    digitalWrite(LIN2, LOW);
    if(vL<-255) vL=-255;
    analogWrite(PWML, (-1)*vL);
  }
  
  if (vR>=0)
  {
    digitalWrite(RIN1, HIGH);
    digitalWrite(RIN2, LOW);
    if(vR>255) vR=255;
    analogWrite(PWMR, vR);
  }

  else if (vR<0)
  {
    digitalWrite(RIN1, LOW);
    digitalWrite(RIN2, HIGH);
    if(vR<-255) vR=-255;
    analogWrite(PWMR, (-1)*vR);
  }
}

void track(double angle){
  int vL=200, vR=200;

  /*if(sum_err<0) 
    vL+=sum_err*k_i;
  else
    vR-=sum_err*k_i;*/

  if(angle>265)
  {
    vR -= 5*(angle-265);
  }
  else if(angle<265 && angle>180)
  {
    vL -= 5*(265-angle);
  }
  else if(angle<180 && angle>95)
  {
    vR -= 5*(angle-95);
  }
  else if(angle<95)
  {
    vL -= 5*(95-angle);
  }
  MotorWriting(vL,vR);
    
}

int t_delay_turn = 2*3.14*15/4.0/(0.9*0.165*(V_A+V_B)/2)*1000;
int t_delay_forw = 15/(0.165*200)*1000;
int t_delay_back = 2500;

void forward(){
  if(sum_err<0) 
    MotorWriting(V_A+sum_err*k_i*2, V_B);
  else
    MotorWriting(V_A, V_B-sum_err*k_i*2);
}
void right(){
  MotorWriting(V_A,(0.6-0.25*V_B/255.0)*V_B);
}
void left(){
  MotorWriting((0.6-0.25*V_A/255.0)*V_A,V_B);
}
void center_turn(){
  MotorWriting(200,-200);
  derail = 1;
}
void cw_turn(){
  MotorWriting(V_A, -0.8*V_B);
  
}
void ccw_turn(){
  MotorWriting(-0.8*V_A, V_B);
}


void movement(int cmd){
  double angle;
  switch(cmd){
    case 0:
      MotorWriting(0,0);
      break;
    case 1:
      forward();
      delay(t_delay_forw);
      break;
    case 2:
      right();
      delay(t_delay_turn);
      break;
    case 3:
      left();
      delay(t_delay_turn);
      break;
    case 4:
      angle=get_tilt();
      while( angle < 225 || angle > 270 )
      {
        center_turn();
        angle=get_tilt();
      }
      break;
    case 5:
      angle=get_tilt();
      while( angle < 50 || angle > 95 )
      {
        cw_turn();
        angle=get_tilt();
      }
      break;
    case 6:
      angle=get_tilt();
      while( angle < 270 || angle > 315 )
      {
        ccw_turn();
        angle=get_tilt();
      }
      break;
  }
}

#endif
