/*
 * 011_SPI_Master_TxRx_TI.c
 *
 *  Created on: Apr 23, 2025
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx.h>
#include <stdio.h>
#include <string.h>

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
	SPIpins.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_HIGH;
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
	SPI2.SPIConfig.SPI_clockSpeed = SPI_CLK_SPEED_DIV32;		// Generates SCK of 500 KHz
	SPI2.SPIConfig.SPI_DFF = SPI_DFF_8BIT;
	SPI2.SPIConfig.SPI_CPOL = SPI_CPOL_0;
	SPI2.SPIConfig.SPI_CPHA = SPI_CPHA_1;		// CPOL=0, CPHA=1 is equivalent to TI TNS320F28379D CPOL=0,CPHA=0
	SPI2.SPIConfig.SPI_SSM = SPI_SSM_DI;
	SPI2.SPIConfig.SPI_SSOE = SET;

	SPI_Init(&SPI2);
}

int main(void)
{
	uint8_t i, TX_len = 0, dummyRead = 0;
	uint8_t bufferTX[] = "This message is transmitted from Controller to Peripheral.\n";
	uint8_t bufferRX[100];

	TX_len = strlen((char *)bufferTX);

	GPIO_buttonInit();
	SPI2_GPIOInit();
	SPI2_init();

	// Disable SPI peripheral
	SPI_PeripheralControl(pSPI2, DISABLE);

	while(1)
	{
		while(!GPIO_readFromPin(pGPIOA, GPIO_PIN0));		// wait until button is pressed
		delay(500);											// Add delay to avoid button debouncing

		// Enable SPI peripheral
		SPI_PeripheralControl(pSPI2, ENABLE);

		// Transmit length of bytes to Slave
		SPI_sendData(pSPI2, &TX_len, 1);
		SPI_receiveData(pSPI2, &dummyRead, 1);

		delay(1);											// Delay for Slave to prepare Transmit Buffer

		// Transmit Data to Slave
		for(i = 0; i <= TX_len; i++)
		{
			SPI_sendData(pSPI2, &bufferTX[i], 1);
			SPI_receiveData(pSPI2, &bufferRX[i], 1);
			delay(1);
		}

		// Disable SPI peripheral
		SPI_PeripheralControl(pSPI2, DISABLE);

		printf("Received Message: %s\n",bufferRX);
	}

	return 0;
}


