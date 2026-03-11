/*
**************************** Author  : Hassan *****************************
**************************** Module  : Car Application   ******************
**************************** Date    : 8/09/2025    ***********************
**************************** Version : 1.0          ***********************
*/
#include <avr/interrupt.h>
#include <avr/io.h>
#define   F_CPU    8000000UL
#include <util/delay.h>
#include <string.h>
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "BitsOperations.h"
#include "DIO_interface.h"
#include "UART_Interface.h"
#include "L298_interface.h"
#include "PWM_interface.h"
#include "TIMER_Interface.h"
#include "HAZARD_interface.h"
#include "HORN_interface.h"
#include "Ultrasonic_Interface.h"

void Ul_Read(void)
{
	u16 r1, r2;
	u32 dist1=0, dist2=0;
	// Sensor 1
	HCSR04Trigger(US1_TRIG_POS);
	r1 = GetPulseWidth(US1_ECHO_POS);
	dist1 = (r1 * 0.034 / 2.0);

	// Sensor 2
	HCSR04Trigger(US2_TRIG_POS);
	r2 = GetPulseWidth(US2_ECHO_POS);
	dist2 = (r2 * 0.034 / 2.0);

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	if (dist1 > 0 && dist1 <= 5)
	{
		SafetyStop_1();
	}
	/*else if (dist1 > 5 && dist1 <= 10)
	{
		Servo_Run();
	}*/

	if (dist2 > 0 && dist2 <= 5)
	{
		SafetyStop_2();
	}

}
/*void Servo_Run()
{
	for(u8 i=0;i<=180;i++)
	{
		SERVO_SetAngle(i);
		_delay_ms(15);
	}
	for(u8 i=180;i>=0;i--)
		{
			SERVO_SetAngle(i);
			_delay_ms(15);
		}
	SERVO_SetAngle(0);

}*/

void SafetyStop_1() {

    	   // Buzzer_On(500, 60);
    	    Hazard_ON();
    	    L298_StopMotorA();
    	    L298_StopMotorB();
    	    _delay_ms(200);
    	    L298_SetMotorA(100, L298_DIR_BACKWARD);
    	    PWM_Start(TIMER0);
    	    L298_SetMotorB(100, L298_DIR_FORWARD);
    	    PWM_Start(TIMER2);
    	    _delay_ms(300);
    	    L298_StopMotorA();
    	    L298_StopMotorB();
    	   // Buzzer_Off();
    	    Hazard_OFF();
    }

void SafetyStop_2() {

	       // Buzzer_On(500, 60);
		    Hazard_ON();
		    L298_StopMotorA();
		    L298_StopMotorB();
		    _delay_ms(200);
		    L298_SetMotorA(100, L298_DIR_FORWARD);
		    PWM_Start(TIMER0);
		    L298_SetMotorB(100, L298_DIR_BACKWARD);
		    PWM_Start(TIMER2);
		    _delay_ms(300);
		    L298_StopMotorA();
		    L298_StopMotorB();
		   // Buzzer_Off();
		    Hazard_OFF();
    }


int main()
{

	HAZARD_Init();
	Timer0_voidTimer0Init();
	Timer0_voidSetCALLBACKNORMAL(Ul_Read);
	Set_GIE();
	L298_Init();
	PWM_Init(TIMER0);
	PWM_Init(TIMER2);
	PWM_Init(TIMER1A);
	UART_voidInit();
	Buzzer_Init();


	//SERVO_Init();



	  // Init sensors
	HCSR04Init(US1_TRIG_POS);
	HCSR04Init(US2_TRIG_POS);

	DIO_u8SetPortDirection(PORTA,0XFF);
	u8 received_data;
	while(1)
	{

	    received_data =UART_RecieveData();
		switch(received_data)
		{
		//!!!!!!!!!!!OP_1!!!!!!!!!!!!!!!
		case 'F': // Forward
			L298_SetMotorA(100,L298_DIR_FORWARD);
			 PWM_Start(TIMER0);
		    L298_SetMotorB(100,L298_DIR_BACKWARD);
		     PWM_Start(TIMER2);
		    break;

		case 'B': // Backward
			L298_SetMotorA(100,L298_DIR_BACKWARD);
			 PWM_Start(TIMER0);
		    L298_SetMotorB(100,L298_DIR_FORWARD);
		    PWM_Start(TIMER2);

		    break;

		case 'L':// Left
			L298_SetMotorA(0,L298_DIR_FORWARD);
			 PWM_Start(TIMER0);
		    L298_SetMotorB(80,L298_DIR_BACKWARD);
		    PWM_Start(TIMER2);
		    break;

		case 'R': // Right
			L298_SetMotorA(80,L298_DIR_FORWARD);
			 PWM_Start(TIMER0);
		    L298_SetMotorB(0,L298_DIR_BACKWARD);
		    PWM_Start(TIMER2);
		    break;

        case 'G':   // Forward Left
            L298_SetMotorA(25,L298_DIR_FORWARD);
            L298_SetMotorB(100,L298_DIR_BACKWARD);
            break;

        case 'H':   // Forward Right
            L298_SetMotorA(100,L298_DIR_FORWARD);
            L298_SetMotorB(25,L298_DIR_BACKWARD);
            break;

        case 'I':   // Backward Left
            L298_SetMotorA(25, L298_DIR_BACKWARD);
            L298_SetMotorB(100,L298_DIR_FORWARD);
            break;

        case 'J':   // Backward Right
            L298_SetMotorA(100,L298_DIR_BACKWARD);
            L298_SetMotorB(25,L298_DIR_FORWARD);
            break;

		case 'S':// Stop
			L298_StopMotorA();
			L298_StopMotorB();
			Buzzer_Off();
		    break;

	   //!!!!!!!!!!!! OP_2!!!!!!!!!!!!!!

        case 'Y':   // Horn On // Horn Off
        	Buzzer_On(2000,80);
            break;

        case 'U':   // Headlight On
        	DIO_u8SetPinValue(PORTA, PIN0, HIGH);
        	DIO_u8SetPinValue(PORTA, PIN1, HIGH);
            break;

        case 'u':   // Headlight Off
        	DIO_u8SetPinValue(PORTA, PIN0, LOW);
        	DIO_u8SetPinValue(PORTA, PIN1, LOW);
            break;

        case 'V':   // Taillight On
        	DIO_u8SetPinValue(PORTA, PIN2, HIGH);
        	DIO_u8SetPinValue(PORTA, PIN3, HIGH);
            break;

        case 'v':   // Taillight Off
        	DIO_u8SetPinValue(PORTA, PIN2, LOW);
        	DIO_u8SetPinValue(PORTA, PIN3, LOW);
            break;

        case 'W':   // Parking On
        	DIO_u8SetPinValue(PORTA, PIN2, HIGH);
            break;

        case 'w':   // Parking Off
        	DIO_u8SetPinValue(PORTA, PIN2, LOW);
            break;

        case 'X':   // Hazard On
        	 Hazard_ON();
            break;

        case 'x':   // Hazard Off
        	 Hazard_OFF();
            break;
            //!!!!!!!!!!!!!!!!OP_3!!!!!!!!!!
        case 'Z':

        	 break;
	   }

   }
 }


