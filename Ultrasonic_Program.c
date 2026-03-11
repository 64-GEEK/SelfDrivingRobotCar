
 #include "STD_Types.h"
#include "BitsOperations.h"
#include "DIO_Interface.h"
#include "Ultrasonic_Interface.h"
/*#include <avr/interrupt.h>
#define  F_CPU 8000000UL
#include <util/delay.h>

// ================= Pins =================
#define TRIG_FRONT  7
#define ECHO_FRONT  2   // INT0
#define TRIG_BACK   6
#define ECHO_BACK   3   // INT1

// ================= Variables =================
static u16 lastDistanceFront = 0;
static u16 lastDistanceBack  = 0;
static void (*Ultrasonic_Callback)(Ultrasonic_Channel) = 0;

// ================= Init =================
void Ultrasonic_Init(void) {
    // Trigger pins
    DIO_u8SetPinDirection(PORTB, TRIG_FRONT, OUTPUT);
    DIO_u8SetPinDirection(PORTB, TRIG_BACK, OUTPUT);

    // Echo pins
    DIO_u8SetPinDirection(PORTD, ECHO_FRONT, INPUT);
    DIO_u8SetPinDirection(PORTD, ECHO_BACK,  INPUT);

    // Timer1 setup (1 tick = 1us @ F_CPU=8MHz, prescaler=8)
    TCCR1A = 0x00;
    TCCR1B = (1 << CS11);   // Prescaler 8
    TCNT1  = 0;

    // External Interrupts INT0 + INT1 on any logical change
    MCUCR &= ~((1<<ISC01)|(1<<ISC00)|(1<<ISC11)|(1<<ISC10));
    MCUCR |= (1<<ISC00) | (1<<ISC10);

    // Enable INT0 + INT1
    GICR |= (1<<INT0) | (1<<INT1);

    // Enable global interrupts
    sei();
}

// ================= Start Measurement =================
void Ultrasonic_StartMeasure(Ultrasonic_Channel channel) {
    if(channel == ULTRASONIC_FRONT) {
        DIO_u8SetPinValue(PORTB, TRIG_FRONT, HIGH);
        _delay_us(15);
        DIO_u8SetPinValue(PORTB, TRIG_FRONT, LOW);
    } else {
        DIO_u8SetPinValue(PORTB, TRIG_BACK, HIGH);
        _delay_us(15);
        DIO_u8SetPinValue(PORTB, TRIG_BACK, LOW);
    }
}

// ================= Get Last Distance =================
u16 Ultrasonic_GetLastDistance(Ultrasonic_Channel channel) {
    return (channel == ULTRASONIC_FRONT) ? lastDistanceFront : lastDistanceBack;
}

// ================= Set Callback =================
void Ultrasonic_SetCallback(void (*func)(Ultrasonic_Channel)) {
    Ultrasonic_Callback = func;
}

// ================= ISR Handlers =================
ISR(INT0_vect) { // Front sensor echo change
    static u16 start = 0;
    u8 val1;
    DIO_u8GetPinValue(PORTD, ECHO_FRONT,&val1);

    if(val1) {
        start = TCNT1;
    } else {
        u16 pulseWidth = TCNT1 - start;
        lastDistanceFront = pulseWidth / 58;   // Convert to cm
        if(lastDistanceFront <= 20 && Ultrasonic_Callback) {
            Ultrasonic_Callback(ULTRASONIC_FRONT);
        }
    }
}

ISR(INT1_vect) { // Back sensor echo change
    static u16 start = 0;
    u8 val2;
    DIO_u8GetPinValue(PORTD, ECHO_BACK,&val2);

    if(val2) {
        start = TCNT1;
    } else {
        u16 pulseWidth = TCNT1 - start;
        lastDistanceBack = pulseWidth / 58;   // Convert to cm
        if(lastDistanceBack <= 20 && Ultrasonic_Callback) {
            Ultrasonic_Callback(ULTRASONIC_BACK);
        }
    }
}
*/

#ifndef F_CPU
#define F_CPU 8000000UL // 8 MHz clock speed
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

// ---- Functions ----
void HCSR04Init(uint8_t trig_pin) {
    US_DDR |= (1 << trig_pin);   // set TRIG as output
    // Echo pins (on PORTD) are automatically input after reset, no need to set DDRD
}

void HCSR04Trigger(uint8_t trig_pin) {
    US_PORT |= (1 << trig_pin);    // High
    _delay_us(15);
    US_PORT &= ~(1 << trig_pin);   // Low
}

uint16_t GetPulseWidth(uint8_t echo_pin) {
    uint32_t i, result;

    // Wait for rising edge
    for (i = 0; i < 600000; i++) {
        if (!(ECHO_PIN_REG & (1 << echo_pin)))
            continue;
        else
            break;
    }

    if (i == 600000)
        return US_ERROR;

    // Setup Timer1
    TCCR1A = 0x00;
    TCCR1B = (1 << CS11);
    TCNT1 = 0x00;

    // Wait for falling edge
    for (i = 0; i < 600000; i++) {
        if (ECHO_PIN_REG & (1 << echo_pin)) {
            if (TCNT1 > 60000)
                break;
            else
                continue;
        } else
            break;
    }

    if (i == 600000)
        return US_NO_OBSTACLE;

    result = TCNT1;
    TCCR1B = 0x00;

    if (result > 60000)
        return US_NO_OBSTACLE;
    else
        return (result >> 1);
}
