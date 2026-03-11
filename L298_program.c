#include "STD_Types.h"
#include "BIT_MATH.h"
#include "DIO_interface.h"
#include "L298_interface.h"
#include "L298_config.h"
#include "L298_private.h"
#include "PWM_interface.h"

void L298_Init(void)
{
	DIO_u8SetPinDirection(L298_PORT, L298_IN1_PIN, OUTPUT);
	DIO_u8SetPinDirection(L298_PORT, L298_IN2_PIN, OUTPUT);
	DIO_u8SetPinDirection(L298_PORT, L298_IN3_PIN, OUTPUT);
	DIO_u8SetPinDirection(L298_PORT, L298_IN4_PIN, OUTPUT);
	DIO_u8SetPinDirection(L298_PORT_B, L298_ENA_PIN, OUTPUT);
	DIO_u8SetPinDirection(L298_PORT_D, L298_ENB_PIN, OUTPUT);
    PWM_Init(TIMER0);
    PWM_Init(TIMER2);
}

void L298_SetMotorA(u8 speed, u8 direction)
{
    if(direction == L298_DIR_FORWARD)
    {
        DIO_u8SetPinValue(L298_PORT, L298_IN1_PIN, HIGH);
        DIO_u8SetPinValue(L298_PORT, L298_IN2_PIN, LOW);
    }
    else if(direction == L298_DIR_BACKWARD)
    {
    	DIO_u8SetPinValue(L298_PORT, L298_IN1_PIN, LOW);
    	DIO_u8SetPinValue(L298_PORT, L298_IN2_PIN, HIGH);
    }
    PWM_SetDuty(TIMER0,speed);
}

void L298_SetMotorB(u8 speed, u8 direction)
{
    if(direction == L298_DIR_FORWARD)
    {
    	DIO_u8SetPinValue(L298_PORT, L298_IN3_PIN, HIGH);
    	DIO_u8SetPinValue(L298_PORT, L298_IN4_PIN, LOW);
    }
    else if(direction == L298_DIR_BACKWARD)
    {
    	DIO_u8SetPinValue(L298_PORT, L298_IN3_PIN, LOW);
    	DIO_u8SetPinValue(L298_PORT, L298_IN4_PIN, HIGH);
    }
    PWM_SetDuty(TIMER2,speed);
}

void L298_StopMotorA(void)
{
	DIO_u8SetPinValue(L298_PORT, L298_IN1_PIN, LOW);
	DIO_u8SetPinValue(L298_PORT, L298_IN2_PIN, LOW);
    PWM_SetDuty(TIMER0,0);
}

void L298_StopMotorB(void)
{
	DIO_u8SetPinValue(L298_PORT, L298_IN3_PIN, LOW);
	DIO_u8SetPinValue(L298_PORT, L298_IN4_PIN, LOW);
    PWM_SetDuty(TIMER2,0);
}
