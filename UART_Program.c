
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "DIO_Interface.h"
#include "DIO_Private.h"
#include "DIO_Config.h"

#include "UART_Interface.h"
#include "UART_Private.h"
#include "UART_Config.h"

#define F_CPU   8000000UL

#include <util/delay.h>

/*********************************************************************************/
/* Function: UART_voidInit			                        				    **/
/* I/P Parameters: Nothing									          		    **/
/* Returns:it returns No thing                                				    **/
/* Desc:This Function initialize UART									       	**/
/*********************************************************************************/
void UART_voidInit (void)
{

	 // Store the low byte of the UBBR
	UBRRL =  (u8) MyUBRR;

	 // Store the High byte of the UBBR
	UBRRH = (u8)((MyUBRR)>>8);

	 //Configuration of UCSRA Register
	UCSRA= ( (U2X<<1) | (MPCM<<0) );

	// Enable Transmit bit(3) and Receive bit(4) in UCSRC Register
	UCSRB = ( (RXEN<<4) | (TXEN<<3) | (UCSZ2<<2) );

	// Configure UCRC Register to make 8-bit data & 1 stop bit & no parity  Asynchronous Mode
	UCSRC = ((URSEL << 7) | (UMSEL << 6) | (UPM1 << 5) | (UPM0 << 4)
			| (USBS << 3) | (UCSZ1 << 2) | (UCSZ0 << 1));

	//set_bit(SREG,7);
}

//void UART_voidInit(void)
//{
//    // Baud rate = 9600 (علي F_CPU = 8MHz)
//    UBRRL = 51;
//    UBRRH = 0;
//
//    // Enable Rx & Tx
//    SET_BIT(UCSRB, RXEN);
//    SET_BIT(UCSRB, TXEN);
//
//    // Frame: 8 data, 1 stop, no parity
//    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);
//}



/*********************************************************************************/
/* Function: UART_TransmitData		                        				    **/
/* I/P Parameters: UART_DataToBeSent						          		    **/
/* Returns:it returns No thing                                				    **/
/* Desc:This Function Sends data 										       	**/
/*********************************************************************************/
/* UART_DataToBeSent Options: 1 byte data										**/
/*********************************************************************************/
void UART_TransmitData (u8 UART_DataToBeSent)
{
	/* So put data in the UDR Register */
	//UDR=UART_DataToBeSent;

	 /* check the bit5 (UDRE) is a flag bit to figure that if the UDR register empty or not */
	while(GET_BIT(UCSRA,5)==0);
	UDR=UART_DataToBeSent;

	//while( ! (UCSRnA & (1<<6)) );
	//clear the transmit interrupt flag
	//SET_BIT(UCSRnA,6);
}

/*********************************************************************************/
/* Function: UART_RecieveData		                        				    **/
/* I/P Parameters: Nothing									          		    **/
/* Returns:it returns u8	                                				    **/
/* Desc:This Function returns data to be received						       	**/
/*********************************************************************************/
u8 UART_RecieveData(void)
{
	//while ( ! (UCSRnA & (1<<7)) );
	while(GET_BIT(UCSRA,7)==0);
	return UDR;

}

//====================================================================================================
void UART_voidSendString(u8 *Copy_u8PrintedData)
{

	u8 iterator=0;
//
//	for (iterator=0;Copy_u8PrintedData[iterator]!='\0';iterator++)
//	{
//		UART_TransmitData(Copy_u8PrintedData[ iterator]);
//
//	}
	/* Send the whole string */
	while(Copy_u8PrintedData[iterator] != '\0')
	{
		UART_TransmitData(Copy_u8PrintedData[iterator]);
		iterator++;
	}

}
void UART_receiveString(u8 *Str)
{
	u8 i = 0;

	/* Receive the first byte */
	Str[i] = UART_RecieveData();

	/* Receive the whole string until the '#' */
	while(Str[i] != '#')
	{
		i++;
		Str[i] = UART_RecieveData();
	}

	/* After receiving the whole string plus the '#', replace the '#' with '\0' */
	Str[i] = '\0';
}
u8 UART_DataAvailable(void)
{
	if (UCSRA & (1 << RXC))
	        return 1;
	else
	        return 0;
}


