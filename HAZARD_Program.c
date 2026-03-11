/*
 * HAZARD_Program.c
 *
 *  Created on: Sep 14, 2025
 *      Author: Hassa
 */
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_interface.h"
#include "TIMER_Interface.h"
#include "HAZARD_interface.h"
#include "HAZARD_config.h"
#define   F_CPU    8000000UL
#include <util/delay.h>

void HAZARD_Init()
{
	DIO_u8SetPinDirection(Hazard_Port,LED_1,OUTPUT);
	DIO_u8SetPinDirection(Hazard_Port,LED_2,OUTPUT);
	DIO_u8SetPinDirection(Hazard_Port,LED_3,OUTPUT);
	DIO_u8SetPinDirection(Hazard_Port,LED_4,OUTPUT);

}

/*volatile u16 hazard_counter = 0;
volatile u8 hazard_state = 0;
volatile u8 hazard_enable = 0;

void FUNC_Hazard(void)
{
    if(hazard_enable==1)
    {
            hazard_state = !hazard_state;

            if(hazard_state)
            {
                DIO_u8SetPinValue(Hazard_Port, LED_1, HIGH);
                DIO_u8SetPinValue(Hazard_Port, LED_2, HIGH);
                DIO_u8SetPinValue(Hazard_Port, LED_3, HIGH);
                DIO_u8SetPinValue(Hazard_Port, LED_4, HIGH);
            }
            else
            {
                DIO_u8SetPinValue(Hazard_Port, LED_1, LOW);
                DIO_u8SetPinValue(Hazard_Port, LED_2, LOW);
                DIO_u8SetPinValue(Hazard_Port, LED_3, LOW);
                DIO_u8SetPinValue(Hazard_Port, LED_4, LOW);
            }
    }

}*/
void Hazard_ON_1(void)
{
	                DIO_u8SetPinValue(Hazard_Port, LED_1, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_2, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_3, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_4, HIGH);
}

void Hazard_ON(void)
{
	u8 i=0;
	            while(i<=6)
	            {
	                DIO_u8SetPinValue(Hazard_Port, LED_1, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_2, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_3, HIGH);
	                DIO_u8SetPinValue(Hazard_Port, LED_4, HIGH);
	                _delay_ms(150);
	                DIO_u8SetPinValue(Hazard_Port,LED_1, LOW);
	                DIO_u8SetPinValue(Hazard_Port,LED_2, LOW);
	                DIO_u8SetPinValue(Hazard_Port,LED_3, LOW);
	                DIO_u8SetPinValue(Hazard_Port,LED_4, LOW);
	                _delay_ms(150);
	                i++;
	            }

}

void Hazard_OFF(void)
{
	//hazard_enable = 0;
     DIO_u8SetPinValue(Hazard_Port,LED_1, LOW);
     DIO_u8SetPinValue(Hazard_Port,LED_2, LOW);
     DIO_u8SetPinValue(Hazard_Port,LED_3, LOW);
     DIO_u8SetPinValue(Hazard_Port,LED_4, LOW);
}

