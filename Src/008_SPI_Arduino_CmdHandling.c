/*
 * 008_SPI_Arduino_CmdHandling.c
 *
 *  Created on: Jun 29, 2024
 *      Author: BHARGAV SAIKIA
 */

/*
 * Project Objective.
 *
 * The STM32 board acts as SPI Master and the Arduino board acts as SPI Slave.
 * Communication happens in Full-Duplex mode.
 *
 *  1.	CMD_LED_CTRL (0x50)	<pin no>	<value>
 *  	<pin no>		: digital LED pin number of the Arduino board (0 to 9) (1 byte)
 *  	<value>			: 1 = ON, 0 = OFF (1 byte)
 *  	Slave Action	: controls the Digital pin -> ON or OFF
 *  	Slave Returns	: None
 *
 *  2.	CMD_SENSOR_READ (0x51)	<Analog Pin Number>
 *  	Analog Pin Number	: Analog Pin Number of the Arduino board (A0 to A5) (1 byte)
 *  	Slave Action		: Slave should read the analog value of the given pin
 *  	Slave Returns		: 1 byte of analog read value
 *
 *  3.	CMD_LED_READ (0x52)	<pin no>
 *  	<pin no>		: digital pin number of the Arduino board (0 to 9) (1 byte)
 *  	Slave Action	: Slave read the status of the given digital LED pin
 *  	Slave Returns	: 1 byte of LED status. 1 = ON, 0 = OFF
 *
 *  4.	CMD_PRINT (0x53)	<len>	<message>
 *  	<len>			: 1 byte of length information of the message to follow
 *  	<message>		: Message of 'len' bytes
 *  	Slave Action	: Receives the message and display it via serial port
 *  	Slave Returns	: None
 *
 *  5.	CMD_ID_READ )0x54)
 *  	No arguments for this command.
 *  	Slave Returns	: 10 bytes of board ID string
 */

#include <stm32f411xx.h>
#include <stdio.h>
#include <string.h>

/*
 * Arduino Command codes
 */
#define CMD_LED_CTRL		0x50
#define CMD_SENSOR_READ		0x51
#define CMD_LED_READ		0x52
#define CMD_PRINT			0x53
#define CMD_ID_READ			0x54

/*
 * Arduino ACK/NACK codes
 */
#define NACK		0xA5
#define ACK			0xF5

/*
 * Analog Pins of Arduino
 */
#define ANA_PIN0	0
#define ANA_PIN1	1
#define ANA_PIN2	2
#define ANA_PIN3	3
#define ANA_PIN4	4
#define ANA_PIN5	5

/*
 * LED control
 */
#define LED_OFF		0
#define LED_ON		1

/*
 * Arduino LED pin
 */
#define LED_PIN		9

/*
 * Transmit/Receive Buffer size
 */
#define BUFFER_SIZE 20

/*
 * PB12	-->	SPI2_NSS
 * PB13	-->	SPI2_SCK
 * PB14	--> SPI2_MISO
 * PB15	--> SPI2_MOSI
 * ALT Function Mode: 5
 */

// Delay function
void delay(uint32_t millisecond)
{
	for(uint32_t i=0; i < millisecond*1140; i++);
}

void GPIO_buttonInit(void)
{
	GPIO_Handle_t GPIOBtn;

	GPIOBtn.pGPIOx = pGPIOA;
	GPIOBtn.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN0;
	GPIOBtn.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);
}

void SPI2_GPIOInit(void)
{
	GPIO_Handle_t SPIpins;
	SPIpins.pGPIOx = pGPIOB;
	SPIpins.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_ALTFN;
	SPIpins.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_PP;
	SPIpins.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;
	SPIpins.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	SPIpins.GPIO_pinConfig.GPIO_pinAltFunc = GPIO_PIN_ALTFN5;

	// Init the SPI_CLK pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN13;
	GPIO_Init(&SPIpins);

	// Init the SPI_MOSI pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN15;
	GPIO_Init(&SPIpins);

	// Init the SPI_MISO pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN14;
	GPIO_Init(&SPIpins);

	// Init the SPI_NSS pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN12;
	GPIO_Init(&SPIpins);
}

void SPI2_init()
{
	SPI_Handle_t SPI2;
	SPI2.pSPIx = pSPI2;
	SPI2.SPIConfig.SPI_deviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2.SPIConfig.SPI_busConfig = SPI_FULL_DUPLEX;
	SPI2.SPIConfig.SPI_clockSpeed = SPI_CLK_SPEED_DIV8;					// Generates SCK of 2 MHz
	SPI2.SPIConfig.SPI_DFF = SPI_DFF_8BIT;
	SPI2.SPIConfig.SPI_CPOL = SPI_CPOL_0;
	SPI2.SPIConfig.SPI_CPHA = SPI_CPHA_0;
	SPI2.SPIConfig.SPI_SSM = SPI_SSM_DI;
	SPI2.SPIConfig.SPI_SSOE = SET;

	SPI_Init(&SPI2);
}

uint8_t SPI_verifyResponse(uint8_t response)
{
	if(response == 0xF5)
	{
		return 1;		// ACK
	}
	return 0;			// NACK
}

int main(void)
{
	uint8_t ret_status = 0;
	uint8_t dataLen;
	uint8_t boardID_Len;
	uint8_t dummyWrite = 0, dummyRead = 0;
	uint8_t arduinoTX[BUFFER_SIZE];							// Buffer to contain Transmit data
	uint8_t arduinoRX[BUFFER_SIZE];							// Buffer to contain Received data
	float sensor_output;

	GPIO_buttonInit();										// Initialize GPIO PA0 pin for button input
	SPI2_GPIOInit();										// Initializes the GPIO PB 12..15 pins as SPI2 peripheral
	SPI2_init();											// Initializes the SPI2 peripheral


	while(1)
	{
		// 1. Send command "CMD_LED_CTRL	<pin no>	<value>"

		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(200);											// Add delay to avoid button debouncing
		SPI_PeripheralControl(pSPI2, ENABLE);				// Enable SPI2 peripheral

		arduinoTX[0] = CMD_LED_CTRL;
		SPI_sendData(pSPI2, arduinoTX, 1);					// Send CMD_LED_CTRL command
		SPI_receiveData(pSPI2, &dummyRead, 1);				// Dummy read to clear RXNE bit

		SPI_sendData(pSPI2, &dummyWrite, 1);				// Send dummy byte to read status
		SPI_receiveData(pSPI2, &ret_status, 1);

		if(ret_status == ACK)
		{
			arduinoTX[0] = LED_PIN;							// Send pin number and value
			arduinoTX[1] = LED_ON;
			SPI_sendData(pSPI2, arduinoTX, 2);
		}

		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));		// Check whether SPI is busy
		SPI_PeripheralControl(pSPI2, DISABLE);				// Disable SPI2 peripheral


		// 2. Send command "CMD_SENSOR_READ <analog pin no>"

		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(200);											// Add delay to avoid button debouncing
		SPI_PeripheralControl(pSPI2, ENABLE);				// Enable SPI2 peripheral

		arduinoTX[0] = CMD_SENSOR_READ;
		SPI_sendData(pSPI2, arduinoTX, 1);					// Send CMD_SENSOR_READ
		SPI_receiveData(pSPI2, &dummyRead, 1);				//  Dummy read to clear RXNE bit

		SPI_sendData(pSPI2, &dummyWrite, 1);				// Send dummy byte to read status
		SPI_receiveData(pSPI2, &ret_status, 1);

		if(ret_status == ACK)								// If ACK received from slave, transmit arguments
		{
			arduinoTX[0] = ANA_PIN0;
			SPI_sendData(pSPI2, arduinoTX, 1);				// Send Analog pin number info
			SPI_receiveData(pSPI2, &dummyRead, 1);			// Read the dummy byte received while sending the command

			delay(4);										// Delay for Arduino to complete ADC conversion
//			while(!SPI_getFlagStatus(pSPI2, SPI_RXNE_FLAG));	// Won't work because Master will be stuck in while loop and won't produce clock
			SPI_sendData(pSPI2, &dummyWrite, 1);			// Send a dummy byte to receive sensor response
			SPI_receiveData(pSPI2, arduinoRX, 1);

			printf("Received Data: %x.\n", arduinoRX[0]);
			sensor_output = (arduinoRX[0]*5.0)/255;
			printf("Sensor Output: %f.\n", sensor_output);
		}

		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));		// Check whether SPI is busy
		SPI_PeripheralControl(pSPI2, DISABLE);				// Disable SPI2 peripheral


		// 3. Send command "CMD_LED_READ <pin no>"

		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(200);
		SPI_PeripheralControl(pSPI2, ENABLE);				// Enable SPI2 peripheral

		arduinoTX[0] = CMD_LED_READ;
		SPI_sendData(pSPI2, arduinoTX, 1);					// Send CMD_LED_READ
		SPI_receiveData(pSPI2, &dummyRead, 1);				//  Dummy read to clear RXNE bit

		SPI_sendData(pSPI2, &dummyWrite, 1);
		SPI_receiveData(pSPI2, &ret_status, 1);

		if(ret_status == ACK)
		{
			arduinoTX[0] = LED_PIN;
			SPI_sendData(pSPI2, arduinoTX, 1);				// Send LED pin number
			SPI_receiveData(pSPI2, &dummyRead, 1);			// Dummy read to clear RXNE bit

			delay(1);										// Delay for Arduino to complete reading LED pin Status
			SPI_sendData(pSPI2, &dummyWrite, 1);
			SPI_receiveData(pSPI2, arduinoRX, 1);

			printf("LED status: %d.\n", arduinoRX[0]);
		}

		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));		// Check whether SPI is busy
		SPI_PeripheralControl(pSPI2, DISABLE);				// Disable SPI2 peripheral


		// 4. Send command "CMD_PRINT <len> <message>"

		char message[] = "Hello World";
		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(200);
		SPI_PeripheralControl(pSPI2, ENABLE);

		arduinoTX[0] = CMD_PRINT;
		SPI_sendData(pSPI2, arduinoTX, 1);					// Send CMD_PRINT
		SPI_receiveData(pSPI2, &dummyRead, 1);				// Dummy read to clear RXNE bit

		SPI_sendData(pSPI2, &dummyWrite, 1);
		SPI_receiveData(pSPI2, &ret_status, 1);

		if(ret_status == ACK)
		{
			strcpy((char *)arduinoTX, message);
			dataLen = strlen(message);

			SPI_sendData(pSPI2, &dataLen, 1);
			SPI_receiveData(pSPI2, &dummyRead, 1);

			SPI_sendData(pSPI2, arduinoTX, dataLen);

//			SPI_sendData(pSPI2, &dummyWrite, 1);			// Reading the last dummy byte - not required mostly
//			SPI_receiveData(pSPI2, &dummyRead, 1);
		}

		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));		// Check whether SPI is busy
		SPI_PeripheralControl(pSPI2, DISABLE);				// Disable SPI2 peripheral


		// 5. Send command "CMD_ID_READ"

		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(200);
		SPI_PeripheralControl(pSPI2, ENABLE);

		arduinoTX[0] = CMD_ID_READ;
		SPI_sendData(pSPI2, arduinoTX, 1);
		SPI_receiveData(pSPI2, &dummyRead, 1);

		SPI_sendData(pSPI2, &dummyWrite, 1);				// Send dummy data to receive ACK
		SPI_receiveData(pSPI2, &ret_status, 1);

		if(ret_status == ACK)
		{
			SPI_sendData(pSPI2, &dummyWrite, 1);			// Send dummy data to receive length of Board ID string
			SPI_receiveData(pSPI2, &boardID_Len, 1);


			uint8_t i;
			for(i=0; i<boardID_Len; i++)
			{
				SPI_sendData(pSPI2, &dummyWrite, 1);
				SPI_receiveData(pSPI2, &arduinoRX[i], 1);
			}
			arduinoRX[i] = '\0';

			printf("Board ID: %s.\n",arduinoRX);
		}

		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));		// Check whether SPI is busy
		SPI_PeripheralControl(pSPI2, DISABLE);				// Disable SPI2 peripheral

	} // End of while loop

	return 0;
}
