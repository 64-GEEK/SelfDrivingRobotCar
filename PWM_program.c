#include <avr/io.h>
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "PWM_interface.h"
#include "PWM_private.h"
#include "PWM_config.h"
#include <util/delay.h>

void PWM_Init(u8 timer)
{
    switch(timer)
    {
        case TIMER0:
            // Fast PWM Mode
            SET_BIT(TCCR0, 3);
            SET_BIT(TCCR0, 6);
            // Non-inverting
            SET_BIT(TCCR0, 5);
            break;

        case TIMER1A:
            // Fast PWM mode with ICR1 top
            SET_BIT(TCCR1A, 7);
            SET_BIT(TCCR1A, 1);
            SET_BIT(TCCR1B, 3);
            SET_BIT(TCCR1B, 4);
            ICR1 = 19999;
            break;

        case TIMER1B:
                   // Fast PWM mode, TOP = ICR1
             SET_BIT(TCCR1A, COM1B1); // non-inverting
             SET_BIT(TCCR1A, WGM11);
             SET_BIT(TCCR1B, WGM12);
             SET_BIT(TCCR1B, WGM13);

                   ICR1 = 2500;   // 20ms period @ F_CPU=8MHz, presc=8

                   DDRD |= (1<<PD4); // OC1B output
                   break;

        case TIMER2:
            // Fast PWM Mode
            SET_BIT(TCCR2, 3);
            SET_BIT(TCCR2, 6);
            // Non-inverting
            SET_BIT(TCCR2, 5);
            break;
    }
}

void PWM_SetDuty(u8 timer, u8 duty)
{
    if(duty > 100) duty = 100;

    switch(timer)
    {
        case TIMER0:
            OCR0 = (duty * 255) / 100;
            break;
        case TIMER1A:
            OCR1A = (duty * ICR1) / 100;
            break;
        case TIMER1B:
            OCR1B = (duty * ICR1) / 100;
            break;
        case TIMER2:
            OCR2 = (duty * 255) / 100;
            break;
    }
}

void PWM_Start(u8 timer)
{
    switch(timer)
    {
        case TIMER0:
            TCCR0 |= (1 << 0) | (1 << 1);  // prescaler = 64
            break;
        case TIMER1A:
        case TIMER1B:
            TCCR1B |= (1 << 1) | (1 << 0); // prescaler = 64
            break;
        case TIMER2:
            TCCR2 |= (1 << 0) | (1 << 1);  // prescaler = 64
            break;
    }
}

void PWM_Stop(u8 timer)
{
    switch(timer)
    {
        case TIMER0:
            TCCR0 &= ~((1 << 0) | (1 << 1) | (1 << 2));
            TCCR0 &= ~((1 << COM01) | (1 << COM00));
            break;
        case TIMER1A:
            TCCR1B &= ~((1 << 0) | (1 << 1) | (1 << 2));
            TCCR1A &= ~((1 << COM1A1) | (1 << COM1A0));
            break;
        case TIMER1B:
            TCCR1B &= ~((1 << 0) | (1 << 1) | (1 << 2));
            TCCR1A &= ~((1 << COM1B1) | (1 << COM1B0));
            break;
        case TIMER2:
            TCCR2 &= ~((1 << 0) | (1 << 1) | (1 << 2));
            TCCR2 &= ~((1 << COM21) | (1 << COM20));
            break;
    }
}



void PWM_SetFrequencyAndDuty(u8 timer, u16 freq, u8 duty)
{
    if(duty > 100) duty = 100;

    switch(timer)
    {
        case TIMER1A:
        {
            u32 top = (F_CPU / (64UL * freq)) - 1;
            ICR1 = top;
            OCR1A = (duty * top) / 100;

            // off PWM
            if(duty == 0)
                TCCR1A &= ~((1<<COM1A1) | (1<<COM1A0));
            else
                TCCR1A |= (1<<COM1A1);  //on PWM

            break;
        }
    }

}























