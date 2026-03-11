/*
 * HORN_interface.h
 *
 *  Created on: Sep 14, 2025
 *      Author: Hassa
 */

#ifndef HORN_INTERFACE_H_
#define HORN_INTERFACE_H_

void Buzzer_Init(void);
void Buzzer_SetFrequency(u16 freq);
void Buzzer_On(u16 Freq,u8 duty);
void Buzzer_Off(void);

#endif /* HORN_INTERFACE_H_ */
