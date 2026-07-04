#ifndef __PID_H
#define __PID_H

float Inc_PI_C 	(float actual,float target);	//电流比例PI
float Inc_PI_C2 (float actual,float target);	//过流保护PI
float Inc_PI_V 	(float actual,float target);	//稳压PI


void PID_Process(void);

#endif
