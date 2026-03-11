#ifndef L298_INTERFACE_H
#define L298_INTERFACE_H

void L298_Init(void);
void L298_SetMotorA(u8 speed, u8 direction);
void L298_SetMotorB(u8 speed, u8 direction);
void L298_StopMotorA(void);
void L298_StopMotorB(void);

#define L298_DIR_FORWARD  1
#define L298_DIR_BACKWARD 0

#endif
