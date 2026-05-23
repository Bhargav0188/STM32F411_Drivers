/*
 * 013_I2C_Master_Receive.c
 *
 *  Created on: Apr 5, 2025
 *  Author: BHARGAV SAIKIA
 */

/* Include library files */
#include <stdio.h>
#include <string.h>
#include <stm32f411xx.h>

#define SLAVE_ADDR	0x68
#define BUFFER_SIZE	50

// Global variables
I2C_Handle_t I2C1;
uint8_t pTxBuffer[BUFFER_SIZE];
uint8_t pRxBuffer[BUFFER_SIZE];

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
 * Function to Initialize GPIO pin for button switch input
 */
void GPIO_ButtonInit(void)
{
	GPIO_Handle_t buttonInput;
	buttonInput.pGPIOx = pGPIOA;
	buttonInput.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN0;
	buttonInput.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_IN;
	buttonInput.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;
	buttonInput.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;

	GPIO_Init(&buttonInput);
}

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
	I2C1_port.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;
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
	I2C1.I2Cconfig.I2C_FmModeDuty = I2C_FM_DUTY_2;
	I2C1.I2Cconfig.I2C_SCLSpeed = I2C_SCL_SPEED_FM400K;

	I2C_Init(&I2C1);
}

int main(void)
{
	uint8_t repeatStart = I2C_REPEAT_START_DI;
	uint8_t length;
	GPIO_ButtonInit();
	I2C1_PortInit();
	I2C1_Init();

	while(1)
	{
		//Wait till Button is pressed.
		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));

		// Wait for 100ms to avoid button de-bouncing
		delay(200);

		repeatStart = I2C_REPEAT_START_EN;

		// Transmit command 0x51 to get length of data from I2C Slave device
		pTxBuffer[0] = 0x51;
		I2C_Master_sendData(&I2C1, pTxBuffer, 1, SLAVE_ADDR, repeatStart);
		I2C_Master_receiveData(&I2C1, &length, 1, SLAVE_ADDR, repeatStart);

		// Transmit command 0x52 to read data from I2C Slave device
		pTxBuffer[0] = 0x52;
		I2C_Master_sendData(&I2C1, pTxBuffer, 1, SLAVE_ADDR, repeatStart);

		repeatStart = I2C_REPEAT_START_DI;
		I2C_Master_receiveData(&I2C1, pRxBuffer, length, SLAVE_ADDR, repeatStart);

		printf("Received message: %s\n", (char *)pRxBuffer);
	}

	return 0;
}
