/***************************************************************************/
// File       [final_project.ino]
// Author     [Erik Kuo]
// Synopsis   [Code for managing main process]
// Functions  [setup, loop, Search_Mode, Hault_Mode, SetState]
// Modify     [2020/03/27 Erik Kuo]
/***************************************************************************/

#define DEBUG // debug flag

#include "mpu_6050.h"
#include <HCSR04.h>
#include <Servo.h>

/*===========================define pin & create module object================================*/
// HC05
//18 TX       ->  RX
//19 RX       <-  TX
// TB6612, 請按照自己車上的接線寫入腳位(左右不一定要跟註解寫的一樣)
#define LIN2    4 //定義 A1 接腳（右）
#define LIN1    3 //定義 A2 接腳（右）
#define PWML    2 //定義 ENA (PWM調速) 接腳
#define RIN2    6 //定義 B1 接腳（左）
#define RIN1    7 //定義 B2 接腳（左）
#define PWMR    8 //定義 ENB (PWM調速) 接腳
#define STBY    5
// HC_SR04
#define echoPin  9
#define trigPin  10
// Servo
Servo servoA;
Servo servoB;
//Button
#define button_out 22
#define button_in 23

/*===========================define pin & create module object===========================*/

/*============setup============*/
void setup()
{
   //bluetooth initialization
   Serial2.begin(9600);
   //Serial window
   Serial.begin(9600);
   //TB6612 pin
   pinMode(PWML, OUTPUT);
   pinMode(PWMR, OUTPUT);
   pinMode(LIN1, OUTPUT);
   pinMode(LIN2, OUTPUT);
   pinMode(RIN1, OUTPUT);
   pinMode(RIN2, OUTPUT);
   pinMode(STBY, OUTPUT);
   //HC_SR04
   pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
   pinMode(echoPin, INPUT); // Sets the echoPin as an Input
   //HCSR04.begin(triggerPin, echoPin);
   //MPU_6050
   mpu_6050_setup();
   //Servo
  servoA.attach(11);
  servoB.attach(12);
  //Button
  pinMode(button_out, OUTPUT);
  pinMode(button_in, INPUT);
  digitalWrite(button_out, HIGH);

#ifdef DEBUG
  Serial.println("Start!");
#endif
}
/*============setup============*/

/*=====Import header files=====*/
#include "track.h"
#include "sg_90.h"
#include "bluetooth.h"
#include "hc_sr04.h"
#include "variables.h"
/*=====Import header files=====*/

/*===========================initialize variables===========================*/
int graphs[500][4];
int step_count=0;
char tmp;
int current_step=0;
int uturn = 0;
int state = 2; //set state to false to halt the car, set state to true to activate the car
double distance, angle;
int start = 0;
/*===========================initialize variables===========================*/

/*===========================declare function prototypes===========================*/
void Search();// search graph
void SetState();// switch the state

/*===========================declare function prototypes===========================*/

/*===========================define function===========================*/
void loop()
{
  //get messages from bluetooth
  while(Serial2.available()>0){
    tmp=Serial2.read();
    if(tmp=='s'){     //change state
      state=Serial2.read()-'0';  
    }
    if(tmp=='v'){
      V_A=Serial2.parseInt();
      Serial2.read();
      V_B=Serial2.parseInt();
    }
    else{             //save lines or curves to be written
      graphs[step_count][0] = int(tmp);
      //Serial.println(graphs[step_count][0]);
      for(int i=1;i<4;i++){
        Serial2.read();
        graphs[step_count][i] = Serial2.parseInt();
        //Serial.println(graphs[step_count][i]);
      }
      step_count++;
      Serial2.read();
    }
  }

  distance=get_distance();
  angle=get_tilt();

  if(state == 0) 
  {
    MotorWriting(0,0);
    servoA.write(90);
    servoB.write(100);
  }
  
  else if (state == 1)
  {
    if(distance<15){
      uturn++;
    }
    else{
      uturn = 0;
    }

    //action
    if (uturn == 3)
    {
      uturn = 0;
      MotorWriting(0,0);
      servoB.write(100);
      servoA.write(0);
      while ( digitalRead(button_in) == 0 ){
        delay(10);
      }
      servoA.write(90);

      if(angle>180)
        movement(5);
      else
        movement(6);
    }
      
    else
    {
      servoB.write(0);
      track(angle);
    }
  }

  else if(state==2){
    if(current_step < step_count){
      if (start == 0)
      {
        //move up
        MotorWriting(0,0);
        servoB.write(100);
        servoA.write(0);
        while ( digitalRead(button_in) == 0 ){
          delay(10);
        }
        servoA.write(90);
        //move right
        for(int i=0;i<500;i++){
          angle=get_tilt();
          track(angle);
        }
        //move down
        MotorWriting(0,0);
        servoA.write(180);
        delay(300);

        start = 1;
      }

      Serial.println(char(graphs[current_step][0]));
      Serial.println(graphs[current_step][1]);
      Serial.println(graphs[current_step][2]);
      Serial.println(graphs[current_step][3]);
      //Serial.print(current_step);
      if(graphs[current_step][0]==int('l')){
        do_line(graphs[current_step][1], graphs[current_step][2], graphs[current_step][3], servoA, servoB);
        current_step++;
      }
      else if(graphs[current_step][0]==int('c')){
        do_curve(graphs[current_step][1], graphs[current_step][2], graphs[current_step][3], servoA,servoB);
        current_step++; 
      }
      else if(graphs[current_step][0]==int('e'))
      {
        current_step++;
        MotorWriting(0,0);
        servoA.write(90);
        servoB.write(100);
        start = 0;

        if (distance < 25)
        {
          uturn = 0;
          MotorWriting(0,0);
          servoB.write(100);
          servoA.write(0);
          while ( digitalRead(button_in) == 0 ){
            delay(10);
          }
          servoA.write(90);

          movement(5);     
          state=3;
        }
      }
      servoA.write(90);
    }
    
  }

  else if (state==3){
    track(angle);
    if(distance<15){
      uturn++;
    }
    else{
      uturn = 0;
    }

    if (uturn == 3)
    {
    uturn = 0;
    movement(4);
    MotorWriting(0,0);
    state=2;
    }
  }

}


/*void write_words()
{
  if (msg == 1)
  {
    send_msg("node");
    msg = 0;
  }
  
  movement(steps[current_step]);
  if (steps[current_step]==FORWARD) 
    sum_err += k*check_err(sensorValue_R3 , sensorValue_R2 , sensorValue_M , sensorValue_L2 , sensorValue_L3);
    k*=0.9;
  if (steps[current_step]!=NOTHING) 
  {
    current_step++;
    msg = 1;
  }
}*/
/*===========================define function===========================*/