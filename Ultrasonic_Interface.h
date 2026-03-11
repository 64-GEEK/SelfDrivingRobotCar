#ifndef ULTRASONIC_INTERFACE_H
#define ULTRASONIC_INTERFACE_H
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
/*
typedef enum {
    ULTRASONIC_FRONT,
    ULTRASONIC_BACK
} Ultrasonic_Channel;


void Ultrasonic_Init(void);
void Ultrasonic_StartMeasure(Ultrasonic_Channel channel);
u16  Ultrasonic_GetLastDistance(Ultrasonic_Channel channel);

// function
void Ultrasonic_SetCallback(void (*func)(Ultrasonic_Channel));
*/

// Ultrasonic 1
#define US1_TRIG_POS PB7
#define US1_ECHO_POS PD2

// Ultrasonic 2
#define US2_TRIG_POS PB6
#define US2_ECHO_POS PD3

#define US_PORT PORTB
#define US_DDR  DDRB

#define ECHO_PIN_REG PIND   // Echo pins are on PORTD

// LEDs
#define leds_port PORTA
#define first_led  PA0
#define second_led PA1
#define third_led  PA2

// Error codes
#define US_ERROR       -1
#define US_NO_OBSTACLE -2

void HCSR04Init(uint8_t trig_pin);
void HCSR04Trigger(uint8_t trig_pin);
uint16_t GetPulseWidth(uint8_t echo_pin);

#endif
