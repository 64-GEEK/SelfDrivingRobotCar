/***************************************************************************************/
/****************************  IMT School Training Center ******************************/
/***************************************************************************************/
/** This file is developed by IMT School training center, All copyrights are reserved **/
/***************************************************************************************/

#include "Std_Types.h"
#include "BitsOperations.h"

#include "TIMER_Interface.h"
#include "Timer_Private.h"
#include "Timer_Config.h"

//#include <stdlib.h>

//#include <avr/interrupt.h>

void (*GP_voidptrTimer0Normal)(void)=NULL;
void (*GP_voidptrTimer0CTC)(void)=NULL;



void Set_GIE(void)
{
	Set_Bit(SREG,I_bit);
}
void Timer0_voidTimer0Init(void)
{
#if   Wave_Gen_Mode   ==Normal_Mode
Clr_Bit(TCCR0_REG,WGM00);
Clr_Bit(TCCR0_REG,WGM01);
Set_Bit(TIMSK_REG,TOIE0);


#elif   Wave_Gen_Mode   ==CTC_Mode
Clr_Bit(TCCR0_REG,WGM00);
Set_Bit(TCCR0_REG,WGM01);

switch(OC0_Action)
{
case    Normal_port_operation:
	Clr_Bit(TCCR0_REG,COM00);
	Clr_Bit(TCCR0_REG,COM01);
	break;

case    Toggle_OC0:
	Set_Bit(TCCR0_REG,COM00);
	Clr_Bit(TCCR0_REG,COM01);
	break;
case    Clear_OC0:
	Clr_Bit(TCCR0_REG,COM00);
	Set_Bit(TCCR0_REG,COM01);
	break;
case    Set_OC0:
	Set_Bit(TCCR0_REG,COM00);
	Set_Bit(TCCR0_REG,COM01);
	break;

default: break;

}
Set_Bit(TIMSK_REG,OCIE0);

#elif Wave_Gen_Mode==FAST_PWM_MODE
Set_Bit(TCCR0_REG,WGM00);
Set_Bit(TCCR0_REG,WGM01);

switch(OC0_Action)

{
case    Normal_port_operation:
	Clr_Bit(TCCR0_REG,COM00);
	Clr_Bit(TCCR0_REG,COM01);
	break;

case    Clear_OC0_On_Compare_match_Set_on_ovf:
	Clr_Bit(TCCR0_REG,COM00);
	Set_Bit(TCCR0_REG,COM01);
	break;
case    Set_OC0_On_Compare_match_Clear_On_ovf:
	Set_Bit(TCCR0_REG,COM00);
	Set_Bit(TCCR0_REG,COM01);
	break;

default: break;


}

#endif


Clr_Bit(TCCR0_REG,CS00);
Set_Bit(TCCR0_REG,CS01);
Clr_Bit(TCCR0_REG,CS02);
}
void Timer0_voidSetCALLBACKNORMAL(void (*ptr_to_func)(void))
{
GP_voidptrTimer0Normal=ptr_to_func;
}
void Timer0_voidSetCALLBACKCTC(void (*ptr_to_func)(void))
{
	GP_voidptrTimer0CTC=ptr_to_func;
}
void Timer0_voidSetCompareValue(u8 Compare_val)
{
   OCR0_REG=Compare_val;
}


void __vector_11(void)	__attribute__((signal));
void __vector_11(void)
{

	static u16 counter=0;
	counter++;
	if(counter==500)

	{
		counter=0;
		TCNT0_REG=192;
	if(GP_voidptrTimer0Normal!=NULL)
	{
		GP_voidptrTimer0Normal();
	}
	}
}


void __vector_10(void)	__attribute__((signal));
void __vector_10(void)
{

	static u16 counter=0;
		counter++;
		if(counter==15625)

		{
			counter=0;
			if(GP_voidptrTimer0CTC!=NULL)
				{
					GP_voidptrTimer0CTC();
				}

		}

}

/////////////////////////////////////////////////////timer1_SERVO/////////////////////////////
/*
void SERVO_Init(void)
{
	///mode:PWM&&fast pwm with my generated icr for servo motor
	TCCR1A_Timer1_REG=0b10100010;
	//prescalar &&rest of mode(fast pwm +ICR)
	TCCR1B_Timer1_REG=0b10011010;

	//set icr(top)to 19999
	ICR1L_Timer1_REG=19999;
	//set specific angle


}
// 0° -> OCR1A = 1000 (1ms)
// 180° -> OCR1A = 2000 (2ms)
void SERVO_SetAngle(u8 angle)
{               //0  +    angle   *
    u32 value = 1000 + ((u32)angle * 1000UL) / 180;
    //set specific angle
    OCR1AL_Timer1= value;
}*/


/*


void SERVO_Init(void)
{
    // mode: Fast PWM with ICR1 as TOP
    // COM1B1:0 = 10 (non-inverting on OC1B), WGM11:10 = 10
    TCCR1A_Timer1_REG = 0b00100010;

    // prescaler + rest of mode (Fast PWM + ICR1)
    // WGM13:12 = 11, CS11 = 1 (prescaler = 8)
    TCCR1B_Timer1_REG = 0b00011010;

    // set ICR1 (TOP) = 19999 -> 20ms period (50Hz for servo)
    ICR1L_Timer1_REG = 19999;
}

// 0° -> OCR1B = 1000 (1ms)
// 180° -> OCR1B = 2000 (2ms)
void SERVO_SetAngle(u8 angle)
{
    u32 value = 1000 + ((u32)angle * 1000UL) / 180;
    OCR1BL = value;
}
*/






















/*

void (* TIMERS_pfTimer0CTC)(void) = NULL;
void(*TIMERS_pfTimer0OVF)(void)=NULL;
/////////////////////////////////////////////GLOBAL INTERRUPT ENABLE /////////////////////////////////////
void Set_GIE(void)
{
	Set_Bit(SREG,7);
}





//////////////////////////////////////////////TIMER0 FUNCTION &MODES//////////////////////////////////
void TIMER_voidTimer0Init(void)
{
#if WAVEFORM_GEN_MODE == NORMAL_MODE
	//Set Timer 0 in NORMAL_MODE
	Clr_Bit(TCCR0_REG, TCCR0_WGM00);
	Clr_Bit(TCCR0_REG, TCCR0_WGM01);
	Set_Bit(TIMSK_REG,0);


#elif WAVEFORM_GEN_MODE == CTC_MODE
	//Set Timer 0 in CTC_MODE
	Clr_Bit(TCCR0_REG, TCCR0_WGM00);
	Set_Bit(TCCR0_REG, TCCR0_WGM01);
	switch(OC0_ACTION)
	{
	case NON_PWM_NORMAL_PORT_OPRETATION:				//Normal Port Operation
		Clr_Bit(TCCR0_REG, TCCR0_COM00);
		Clr_Bit(TCCR0_REG, TCCR0_COM01);
		break;
	case NON_PWM_TOGGLE_OC0_ON_COMPARE_MATCH:	        //Toggle OC0 on Compare Match
		Set_Bit(TCCR0_REG, TCCR0_COM00);
		Clr_Bit(TCCR0_REG, TCCR0_COM01);
		break;
	case NON_PWM_CLEAR_OC0_ON_COMPARE_MATCH:	        //Clear OC0 on Compare Match
		Clr_Bit(TCCR0_REG, TCCR0_COM00);
		Set_Bit(TCCR0_REG, TCCR0_COM01);
		break;
	case NON_PWM_SET_OC0_ON_COMPARE_MATCH:	            //Set OC0 on Compare Match
		Set_Bit(TCCR0_REG, TCCR0_COM00);
		Set_Bit(TCCR0_REG, TCCR0_COM01);
		break;
	default: break;
	}
	Set_Bit(TIMSK_REG,1);

#elif WAVEFORM_GEN_MODE == FAST_PWM_MODE
//Set Timer 0 in FAST_PWM_MODE
Set_Bit(TCCR0_REG, TCCR0_WGM00);
Set_Bit(TCCR0_REG, TCCR0_WGM01);
switch(OC0_ACTION)
{
case FAST_PWM_NORMAL_PORT_OPRETATION:						//Normal Port Operation
															Clr_Bit(TCCR0_REG, TCCR0_COM00);
															Clr_Bit(TCCR0_REG, TCCR0_COM01);
															break;
case FAST_PWM_CLEAR_OC0_ON_COMPARE_MATCH__SET_OC0_ON_TOP:	//Set The "Clear On Compare, Sets On TOP" Mode (Non-Inverted)
															Clr_Bit(TCCR0_REG, TCCR0_COM00);
															Set_Bit(TCCR0_REG, TCCR0_COM01);
															break;
case FAST_PWM_SET_OC0_ON_COMPARE_MATCH__CLEAR_OC0_ON_TOP:	//Set The "Set On Compare, Clear On TOP" Mode (Inverted)
															Set_Bit(TCCR0_REG, TCCR0_COM00);
															Set_Bit(TCCR0_REG, TCCR0_COM01);
													break;
}

#endif
	//Set The Prescaler to be 8
	TCCR0_REG &= 0b11111000;
	TCCR0_REG |= 0b00000010;
}

////////////////////FUNCTION TO ASSIGN A VALUE IN OCR0///////////////////////////////
void TIMER_voidTimer0SetCompareValue(u8 Copy_u8CompareValue)
{
	//Set The Compare Value to the OCR0 Register
	OCR0_REG = Copy_u8CompareValue;
}
/////////////////////////SET CALLBACK FOR OVF INTERRUPT FOR TIMER 0/////////////////////////////////////
void TIMER_voidTimer0SetCallBackNORMAL(void (*Copy_pvNotificationFunction)(void))
{
	//Assign the function address to the global pointer to function
	TIMERS_pfTimer0OVF = Copy_pvNotificationFunction;
}

///////////////////////////////SET CALLBACK FOR CTC INTERRUPT FOR TIMER0///////////////////////////////////
void TIMER_voidTimer0SetCallBackCTC(void (*Copy_pvNotificationFunction)(void))
{
	//Assign the function address to the global pointer to function
	TIMERS_pfTimer0CTC= Copy_pvNotificationFunction;
}



//TOGGLE LED EACH SECOND:-
// Prototype for ISR of TIMER0 OVF
void __vector_11(void)	__attribute__((signal));
void __vector_11(void)
{
	static u16 Local_u16OCounterOVF = 0;
	Local_u16OCounterOVF++;
	if(Local_u16OCounterOVF == 3907)
	{
		// UpdatePreload Value
	    TCNT0_REG= 192;
		//Clear the OVF Counter
		Local_u16OCounterOVF = 0;
		//Call App function
		if(TIMERS_pfTimer0OVF != NULL)
		{
			TIMERS_pfTimer0OVF();
		}
	}
}

// Prototype for ISR of TIMER0 CTC
void __vector_10 (void) __attribute__((signal));
void __vector_10 (void)
{

	static u16 Local_u16OCounterCTC = 0;
	Local_u16OCounterCTC++;
	if(Local_u16OCounterCTC == 15625)
	{
      //Clear CounterCTC = 0
		Local_u16OCounterCTC = 0;
		// Call CallBack  function
		if(TIMERS_pfTimer0CTC != NULL)
		{
			TIMERS_pfTimer0CTC();
		}
	}


}





///////////////////////////////////////////////////////SERVO MOTOR &TIMER 1////////////////////////////////////
void SERVO_voidInit(void)
{

	//MODE=>FAST PWM=>CLEAR ON COMPARE MATCH
	TIMER1_TCCR1A=0b10100010;
	//REST OF MODE &prescalar-->8
	TIMER1_TCCR1B=0b10011010;
	//set ovf value
	TIMER1_ICR1L=19999;
	//set angle
	TIMER1_OCR1AL=1999;

}
*/
