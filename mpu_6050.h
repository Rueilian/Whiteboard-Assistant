#ifndef MPU_6050_H_INCLUDED
#define MPU_6050_H_INCLUDED

// Basic demo for accelerometer readings from Adafruit MPU6050

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#define pi 3.14159265

Adafruit_MPU6050 mpu;
double tilt=0, tilt_y=0, tilt_z=0;
int t=0;

void mpu_6050_setup() {
  Serial.begin(9600);
  while (!Serial)
    delay(10);

  Serial.println("Adafruit MPU6050 test!");

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.print("Accelerometer range set to: ");
  switch (mpu.getAccelerometerRange()) {
  case MPU6050_RANGE_2_G:
    Serial.println("+-2G");
    break;
  case MPU6050_RANGE_4_G:
    Serial.println("+-4G");
    break;
  case MPU6050_RANGE_8_G:
    Serial.println("+-8G");
    break;
  case MPU6050_RANGE_16_G:
    Serial.println("+-16G");
    break;
  }
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  Serial.print("Gyro range set to: ");
  switch (mpu.getGyroRange()) {
  case MPU6050_RANGE_250_DEG:
    Serial.println("+- 250 deg/s");
    break;
  case MPU6050_RANGE_500_DEG:
    Serial.println("+- 500 deg/s");
    break;
  case MPU6050_RANGE_1000_DEG:
    Serial.println("+- 1000 deg/s");
    break;
  case MPU6050_RANGE_2000_DEG:
    Serial.println("+- 2000 deg/s");
    break;
  }

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.print("Filter bandwidth set to: ");
  switch (mpu.getFilterBandwidth()) {
  case MPU6050_BAND_260_HZ:
    Serial.println("260 Hz");
    break;
  case MPU6050_BAND_184_HZ:
    Serial.println("184 Hz");
    break;
  case MPU6050_BAND_94_HZ:
    Serial.println("94 Hz");
    break;
  case MPU6050_BAND_44_HZ:
    Serial.println("44 Hz");
    break;
  case MPU6050_BAND_21_HZ:
    Serial.println("21 Hz");
    break;
  case MPU6050_BAND_10_HZ:
    Serial.println("10 Hz");
    break;
  case MPU6050_BAND_5_HZ:
    Serial.println("5 Hz");
    break;
  }

  //Serial.println("");
  delay(100);
}

double get_tilt() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  tilt_y=asin(a.acceleration.y/9.8)*180/pi;
  tilt_z=acos(a.acceleration.z/9.8)*180/pi;

  if(abs(tilt_y)<45){
    if(a.acceleration.z>0){
      tilt=(tilt_y+360);
      if(tilt>360)
        tilt-=360;
    }
    else
      tilt=180-tilt_y;
  }
  else{
    if(a.acceleration.y>0)
      tilt=tilt_z;
    else
      tilt=360-tilt_z;
  }

  
  t++;
  if(t==10){
    //Serial.println(tilt);
    t=0;
  }
  return tilt;

}

#endif // MPU_6050_H_INCLUDED
