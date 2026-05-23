/*
 * 016_I2C_Slave_TX_LargeString.c
 *
 *  Created on: Nov 29, 2025
 *  Author: BHARGAV SAIKIA
 *
 */

/* Include library files */
#include <stdio.h>
#include <string.h>
#include <stm32f411xx.h>

#define MY_ADDR	0x68
#define BUFFER_SIZE	500

// Global variables
uint32_t data_len=0;
I2C_Handle_t I2C1;
uint8_t pTxBuffer[BUFFER_SIZE] = "STM32 Target mode testing. This is to send a large amount of data to the Arduino board which is acting as an I2C Controller here. However, the ‘wire.h’ library which is used by the Arduino to carry out I2C transactions cannot support more than 32 bytes of data. This is a modified sketch which does multiple transaction of 32 bytes each until all bytes are received.";
// Total characters in pTxBuffer = 370 or 0x172

// Delay function
void delay(uint32_t millisecond)
{
	for(uint32_t i=0; i < millisecond*1140; i++);
}

/***************************************************
 * PB6 --> I2C1_SCL
 * PB7 --> I2C1_SDA
 * Alternate Function Mode --> AF04
 ***************************************************/


/*
 * Function to Initialize I2C1 port pins
 */
void I2C1_PortInit(void)
{
	GPIO_Handle_t I2C1_port;
	I2C1_port.pGPIOx = pGPIOB;
	I2C1_port.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_ALTFN;
	I2C1_port.GPIO_pinConfig.GPIO_pinAltFunc = GPIO_PIN_ALTFN4;
	I2C1_port.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_OD;
	I2C1_port.GPIO_pinConfig.GPIO_pinPUPD = GPIO_PIN_PU;
	I2C1_port.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_MED;

	// Initialize SCL pin
	I2C1_port.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN6;
	GPIO_Init(&I2C1_port);

	// Initialize SDA pin
	I2C1_port.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN7;
	GPIO_Init(&I2C1_port);
}

/*
 * Function to Initialize I2C1 peripheral
 */
void I2C1_Init(void)
{
	I2C1.pI2Cx = pI2C1;
	I2C1.I2Cconfig.I2C_AckCtrl = ENABLE;
	I2C1.I2Cconfig.I2C_ClkStretch = I2C_CLK_STRETCH_EN;
	I2C1.I2Cconfig.I2C_SlaveAddress = MY_ADDR;
	I2C1.I2Cconfig.I2C_FmModeDuty = I2C_FM_DUTY_2;
	I2C1.I2Cconfig.I2C_SCLSpeed = I2C_SCL_SPEED_SM100K;

	I2C_Init(&I2C1);
}

int main(void)
{
	data_len = strlen((char *)pTxBuffer);

	I2C1_PortInit();
	I2C1_Init();

	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

	I2C_TargetEnableDisableCallbackEvents(I2C1.pI2Cx, ENABLE);

	// Enable I2C peripheral
	I2C_PeripheralControl(I2C1.pI2Cx, ENABLE);

	// Enable auto ACK
	I2C_ACKcontrol(I2C1.pI2Cx, ENABLE);

	/**
	 * Device is in Target mode. So idles infinitely.
	 * When any event occurs such as data is received or to be sent,
	 * it is handled by the event callback functions.
	 */
	while(1);
}

void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1);
}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
	static uint32_t DataCount = 0;
	static uint32_t w_ptr = 0;
	static uint8_t commandCode = 0;

	if(AppEv == I2C_ERROR_AF)
	{
		/**
		 * This occurs only when Target is Transmitting
		 * and Controller sent NACK which means it doesn't want any more data
		 */
		if(!(commandCode == 0x52))
		{
			commandCode = 0xFF; // Set to some invalid command code
		}
		else
		{
			/**
			 * ADDED LINE: this line is needed in order not to lose one byte per I2C
			 * transaction since we write one byte to DR register but we receive NACK
			 * and that byte is never transmitted
			 */
			w_ptr--;
		}

		//reset DataCount to indicate end of transmission
		DataCount = 0;

		//Slave concludes it sent all the bytes when w_ptr reaches data_len
		if(w_ptr >= (data_len))
		{
			w_ptr=0;
			commandCode = 0xFF;
		}

	}
	else if(AppEv == I2C_EVENT_STOP)
	{
		//This will happen during end of slave reception
		//slave concludes end of Rx

		DataCount = 0;
	}
	else if (AppEv == I2C_EVENT_SEND_DATA)
	{
		// Controller is expecting data
		if(commandCode == 0x51)
		{
			//Here we are sending 4 bytes of length information
			I2C_Slave_sendData(pI2CHandle->pI2Cx,((data_len >> ((DataCount % 4) * 8)) & 0xFF));
			DataCount++;
		}
		else if (commandCode == 0x52)
		{
			//Send the contents of pTxBuffer indexed by w_ptr
			I2C_Slave_sendData(pI2CHandle->pI2Cx, pTxBuffer[w_ptr++]);
		}
	}
	else if (AppEv == I2C_EVENT_RCV_DATA)
	{
		// Controller is transmitting data or commands
		commandCode = I2C_Slave_receiveData(pI2CHandle->pI2Cx);
	}
}
