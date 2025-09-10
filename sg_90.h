#ifndef SG_90_H_INCLUDED
#define SG_90_H_INCLUDED

 int servo_speed[14]={ 150, 136, 123, 113, 106, 90 , 90 , 90 , 86 , 80  , 72  , 62  , 47  , 15 };
//relative speed 放   -540 -450 -360 -270 -180   0    0    0   180   270   360   450   540  630 收

//邏輯：輸入有向角、長度、筆抬起落下，輸出servoB angle、車輪向左或向右之車速、servoA_speed、delay time

void do_line(double length, int angle, int en, Servo servoA, Servo servoB){
  if(en==1)
    servoB.write(0);//write
  else
    servoB.write(100);//not write

  //calculate wheel tt motors and servoA 
  double slope = tan(angle*3.14159/180);
  int y;
  if( angle<=63 || angle>=297){
    MotorWriting(V_A,V_B);
    slope = 3*slope+6;
  }
  else if( angle==90){
    MotorWriting(0,0);
    slope = 12;
  }
   else if(angle==270 ){
    MotorWriting(0,0);
    slope = 0;
  }
  else if( angle>=117 && angle<=243 ){
    MotorWriting(-V_A,-V_B);
    slope = -3*slope+6;
  }
  else  //error case
    slope = 6; //stop

  int fslope = floor(slope);
  int cslope = ceil(slope);
  if(slope==fslope && slope==cslope)
    y=servo_speed[fslope];
  else
    y = round( (servo_speed[fslope]*(cslope-slope) + servo_speed[cslope]*(slope-fslope)) / (cslope-fslope) ); //線性內插

  //Serial.println(angle);
  //Serial.println(en);
  //Serial.println(",");
  servoA.write(y);

  if(angle==90 || angle==270)
    delay (length*100);
  else
    delay (abs(length*cos(angle*3.14159/180)*200));
}

void do_curve(int radius, int degree, int begin, Servo servoA, Servo servoB){
  double angle;
  if(begin==45){
    //servoA.write(180);
    //delay(700);
    servoB.write(0);
    MotorWriting(-V_A,-V_B);
    for(int i =47; i<=47+degree*103/90; i++){
      servoA.write(i);
      delay(12);
    }
  }
  else if (begin==90){
    servoB.write(0);
    for(int i =90; i<=90-degree*30/45; i++){
      servoA.write(i);
      MotorWriting(V_A,V_B);
      delay(12);
    }
  }
  else if(begin==135){
    //servoA.write(180);
    //delay(700);
    servoB.write(0);
    for(int i =47; i<=47-degree*103/90; i++){
      servoA.write(i);
      MotorWriting(V_A,V_B);
      delay(12);
    }
  }
  else if(begin==225){
    servoB.write(0);
    for(int i =150; i>=150-degree*103/90; i--){
      servoA.write(i);
      MotorWriting(V_A, V_B);
      delay(12);
    }
  }
  else if(begin==315){
    servoB.write(0);
    MotorWriting(-V_A,-V_B);
    for(int i =150; i>=150+degree*150/90; i--){
      servoA.write(i);
      delay(12);
    }
  }
  
   servoA.write(90);
}

#endif