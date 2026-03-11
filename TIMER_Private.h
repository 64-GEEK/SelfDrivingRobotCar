/***************************************************************************************/
/****************************  IMT School Training Center ******************************/
/***************************************************************************************/
/** This file is developed by IMT School training center, All copyrights are reserved **/
/***************************************************************************************/

#ifndef TIMER_PRIVATE_H
#define TIMER_PRIVATE_H


#define SREG           *((volatile u8*)0x5f)
#define I_bit               7


/**************************************************************************************************/
/****************************************** TIMER 0 REGISTERS *************************************/
/**************************************************************************************************/

#define  TCNT0_REG                         *((volatile u8*)0x52)



#define  OCR0_REG                         *((volatile u8*)0x5c)


#define  TIMSK_REG                         *((volatile u8*)0x59)
#define   TOIE0                               0
#define     OCIE0                             1


#define  TCCR0_REG                         *((volatile u8*)0x53)


#define  WGM00                                   6
#define  WGM01                                   3
#define  COM00                                   4
#define  COM01                                   5
#define  CS00                                   0
#define  CS01                                   1
#define  CS02                                  2
////////////////////////modes of ctc for oc0////////////////////////////
#define   Normal_port_operation                0
#define   Toggle_OC0                            1
#define   Clear_OC0                            2
#define   Set_OC0                            3
////////////////////////modes of pwm for oc0////////////////////////////////
#define Clear_OC0_On_Compare_match_Set_on_ovf    2
#define Set_OC0_On_Compare_match_Clear_On_ovf    3


////////////////////////////Timer1 registers///////////////////////////
#define TCCR1A_Timer1_REG *((volatile u8*)0x4F)
#define TCCR1B_Timer1_REG *((volatile u8*)0x4E)
#define OCR1AH_Timer1    *((volatile u8*)0x4B)
#define OCR1AL_Timer1     *((volatile u16*)0x4A)
#define ICR1L_Timer1_REG *((volatile u16*)0x46)
#define ICR1H_Timer1_REG *((volatile u8*)0x47)

///////////////////////////NULL/////////////////////////////////

#define    NULL                     (void*)0x00
















/*
#define     TCCR0_REG		      *((volatile u8 *)(0x53))		// Timer/Counter0 Control Register
#define     TCCR0_FOC0            7								// Force On Compare
#define     TCCR0_WGM00           6                             // Wave Generation Mode 0
#define     TCCR0_COM01           5                             // Compare match output mode 1
#define     TCCR0_COM00           4                             // Compare match output mode 0
#define     TCCR0_WGM01           3                             // Wave Generation Mode 1
#define     TCCR0_CS02            2                             // Clock Select 02
#define     TCCR0_CS01            1                             // Clock Select 01
#define     TCCR0_CS00            0                             // Clock Select 00

#define     TCNT0_REG		      *((volatile u8 *)(0x52))		// Timer/Counter0 Register

#define     OCR0_REG		      *((volatile u8 *)(0x5C))		// Output Compare0 Register

#define     TIMSK_REG		      *((volatile u8 *)(0x59))		// Timer0 Mask Register
#define     TIMSK_TOIE0           0								// Timer Overflow Interrupt Enable
#define     TIMSK_OCIE0           1                             // Timer On Compare Interrupt Enable
#define		TIMSK_TOIE1		      2								// Timer/Counter1 Overflow Interrupt Enable
#define		TIMSK_OCIE1B	      3								// Timer/Counter1 Output Compare B Interrupt Enable
#define		TIMSK_OCIE1A	      4								// Timer/Counter1 Output Compare A Interrupt Enable
#define		TIMSK_TICIE1	      5								// Timer/Counter1 Input Capture Interrupt Enable
#define     TIMSK_TOIE2           6								// Timer/Counter2 Overflow Interrupt Enable
#define     TIMSK_OCIE2           7								// Timer/Counter2 Output Compare Interrupt Enable

#define     TIFR_REG              *((volatile u8 *)(0x58))		// Timer/Counter0 Interrupt Flag Register
#define     TIFR_TOV0             0								// Timer/Counter0 Overflow flag
#define     TIFR_OCF0             1                             // Timer/Counter0 Output Compare flag
#define		TIFR_TOV1		      2								// Timer/Counter1 Overflow Flag
#define		TIFR_OCF1B		      3								// Timer/Counter1 Output Compare B Flag
#define		TIFR_OCF1A		      4								// Timer/Counter1 Output Compare A Flag
#define		TIFR_ICF1		      5								// Timer/Counter1 Input Capture Flag
#define     TIFR_TOV2             6								// Timer/Counter2 Overflow flag
#define     TIFR_OCF2             7                             // Timer/Counter2 Output Compare flag


#define     NULL                 (void*)0x00
#define  SREG                      *((volatile u8 *)(0x5f))


///////////////////////OC0 MODE/////////////////////////////
#define  NON_PWM_NORMAL_PORT_OPRETATION           0
#define  NON_PWM_TOGGLE_OC0_ON_COMPARE_MATCH      1
#define  NON_PWM_CLEAR_OC0_ON_COMPARE_MATCH       2
#define NON_PWM_SET_OC0_ON_COMPARE_MATCH          3



#define  FAST_PWM_NORMAL_PORT_OPRETATION                       0
#define FAST_PWM_CLEAR_OC0_ON_COMPARE_MATCH__SET_OC0_ON_TOP    1
#define FAST_PWM_SET_OC0_ON_COMPARE_MATCH__CLEAR_OC0_ON_TOP    2


//for mode
#define TIMER1_TCCR1A      *((volatile u8 *)0x4F)
#define TIMER1_TCCR1B      *((volatile u8 *)0x4E)
//for clearing at ocr
#define TIMER1_OCR1AH      *((volatile u8 *)0x4B)
#define TIMER1_OCR1AL     *((volatile u16 *)0x4A)
//for managing ovf value
#define TIMER1_ICR1L      *((volatile u16 *)0x46)
#define TIMER1_ICR1H      *((volatile u8 *)0x47)
*/
#endif
