#ifndef VARIABLES_H_INCLUDED
#define VARIABLES_H_INCLUDED

extern int sensorValue_R3=0, sensorValue_R2=0, sensorValue_M=0, sensorValue_L2=0, sensorValue_L3=0; //紅外線模組的讀值(0->white,1->black)
extern int V_A = 130; //set your own value for motor power
extern int V_B = 130;
extern int derail = 0; // -1 for right-derailment, 1 for left-derailment
extern double sum_err = 0; //I Control, negative for left slower, positive for right slower
extern double k_i = 0; //I Control
extern int servo_err = 0;

#endif // VARIABLES_H_INCLUDED
