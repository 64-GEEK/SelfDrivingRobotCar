#ifndef PWM_INTERFACE_H
#define PWM_INTERFACE_H

#include "STD_TYPES.h"


void PWM_Init(u8 timer);
void PWM_SetDuty(u8 timer, u8 duty);
void PWM_Start(u8 timer);
void PWM_Stop(u8 timer);
void PWM_SetFrequencyAndDuty(u8 timer, u16 freq, u8 duty);

/*void SERVO180_Init(void);
void SERVO180_SetAngle(u8 angle);
u8 ScanForClear(void);*/

#define TIMER0   0
#define TIMER1A  1
#define TIMER1B  2
#define TIMER2   3


//#define PWM_PRESCALER_1    1
//#define PWM_PRESCALER_8    2
//#define PWM_PRESCALER_64   3
//#define PWM_PRESCALER_256  4
//#define PWM_PRESCALER_1024 5

#endif
