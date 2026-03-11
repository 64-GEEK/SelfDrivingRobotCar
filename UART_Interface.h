/***************************************************************************************/
/****************************  IMT School Training Center ******************************/
/***************************************************************************************/
/** This file is developed by IMT School training center, All copyrights are reserved **/
/***************************************************************************************/
#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_


void UART_voidInit (void);
void UART_TransmitData (u8 UART_DataToBeSent);
u8 UART_RecieveData(void);

void UART_voidSendString(u8 *Copy_u8PrintedData);
void UART_receiveString(u8 *Str);

u8 UART_DataAvailable(void);

#endif
