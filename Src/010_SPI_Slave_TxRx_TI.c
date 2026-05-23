/*
 * 010_SPI_Slave_TxRx.c
 *
 *  Created on: Apr 20, 2025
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
	SPI2.SPIConfig.SPI_deviceMode = SPI_DEVICE_MODE_SLAVE;
	SPI2.SPIConfig.SPI_busConfig = SPI_FULL_DUPLEX;
	SPI2.SPIConfig.SPI_clockSpeed = SPI_CLK_SPEED_DIV8;		// Don't care in SLAVE Mode
	SPI2.SPIConfig.SPI_DFF = SPI_DFF_8BIT;
	SPI2.SPIConfig.SPI_CPOL = SPI_CPOL_0;
	SPI2.SPIConfig.SPI_CPHA = SPI_CPHA_1;		// CPOL=0, CPHA=1 is equivalent to TI TNS320F28379D CPOL=0,CPHA=0
	SPI2.SPIConfig.SPI_SSM = SPI_SSM_DI;
	SPI2.SPIConfig.SPI_SSOE = RESET;

	SPI_Init(&SPI2);
}

int main(void)
{
	uint8_t i, length = 0, dummyWrite = 0x24;
	uint8_t bufferTX[] = "This message is transmitted from Peripheral to Controller.\n";
	uint8_t bufferRX[100];

	SPI2_GPIOInit();
	SPI2_init();

	// Enable SPI peripheral
	SPI_PeripheralControl(pSPI2, ENABLE);

	while(1)
	{
		// Receive length of bytes from Master
		SPI_sendData(pSPI2, &dummyWrite, 1);
		SPI_receiveData(pSPI2, &length, 1);

		// Receive Data from master
		for(i = 0; i <= length; i++)
		{
			SPI_sendData(pSPI2, &bufferTX[i], 1);
			SPI_receiveData(pSPI2, &bufferRX[i], 1);
		}

		printf("Received Message: %s\n",bufferRX);
	}

	return 0;
}
