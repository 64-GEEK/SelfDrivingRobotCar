/***************************************************************************************/
/****************************  IMT School Training Center ******************************/
/***************************************************************************************/
/** This file is developed by IMT School training center, All copyrights are reserved **/
/***************************************************************************************/

#ifndef    TIMER_INTERFACE_H
#define    TIMER_INTERFACE_H


#define    Normal_Mode      			                            0
#define    PWM_OR_PHASE_COTROL                                      1
#define    CTC_Mode                                                 2
#define    FAST_PWM_MODE                                            3
#define  OCR0_REG                         *((volatile u8*)0x5c)

void Set_GIE(void);
void Timer0_voidTimer0Init(void);
void Timer0_voidSetCALLBACKNORMAL(void (*ptr_to_func)(void));
void Timer0_voidSetCALLBACKCTC(void (*ptr_to_func)(void));
void Timer0_voidSetCompareValue(u8 Compare_val);
void SERVO_Init(void);
void SERVO_SetAngle(u8 angle);















/*
//Public Macros
#define    NORMAL_MODE      			                            0
#define    PWM_OR_PHASE_COTROL                                      1
#define    CTC_MODE                                                 2
#define    FAST_PWM_MODE                                            3

void Set_GIE(void);
void TIMER_voidTimer0Init(void);
void TIMER_voidTimer0SetCompareValue(u8 Copy_u8CompareValue);
void TIMER_voidTimer0SetCallBackNORMAL(void (*Copy_pvNotificationFunction)(void));
void TIMER_voidTimer0SetCallBackCTC(void (*Copy_pvNotificationFunction)(void));
void SERVO_voidInit(void);
*/
#endif
