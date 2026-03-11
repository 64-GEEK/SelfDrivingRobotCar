#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_interface.h"
#include "HORN_interface.h"
#include "HORN_config.h"
#include  "PWM_interface.h"



void Buzzer_Init(void)
{

    DIO_u8SetPinDirection(Horn_Port,Horn_Pin, OUTPUT);

}


void Buzzer_On(u16 Freq,u8 duty)
{
    PWM_SetFrequencyAndDuty(TIMER1A, Freq, duty);
    PWM_Start(TIMER1A);
}

void Buzzer_Off(void)
{
	 PWM_Stop(TIMER1A);
	 DIO_u8SetPinValue(Horn_Port,Horn_Pin, LOW);
}

