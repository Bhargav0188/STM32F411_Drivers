/*
 * 006_SPI_TX_testing.c
 *
 *  Created on: Jun 24, 2024
 *      Author: BHARGAV SAIKIA
 */

/*
 * PB12	-->	SPI2_NSS
 * PB13	-->	SPI2_SCK
 * PB14	--> SPI2_MISO
 * PB15	--> SPI2_MOSI
 * ALT Function Mode: 5
 */

#include <stm32f411xx.h>
#include <string.h>

void SPI2_GPIOInit(void)
{
	GPIO_Handle_t	SPIpins;
	SPIpins.pGPIOx = pGPIOB;
	SPIpins.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_ALTFN;
	SPIpins.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_PP;
	SPIpins.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;
	SPIpins.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	SPIpins.GPIO_pinConfig.GPIO_pinAltFunc = GPIO_PIN_ALTFN5;

	// Initialize the SPI_CLK pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN13;
	GPIO_Init(&SPIpins);

	// Initialize the SPI_MOSI pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN15;
	GPIO_Init(&SPIpins);

//	// Initialize the SPI_MISO pin
//	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN14;
//	GPIO_Init(&SPIpins);
//
	// Initialize the SPI_NSS pin
	SPIpins.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN12;
	GPIO_Init(&SPIpins);
}

void SPI2_init()
{
	SPI_Handle_t SPI2;
	SPI2.pSPIx = pSPI2;
	SPI2.SPIConfig.SPI_deviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2.SPIConfig.SPI_busConfig = SPI_FULL_DUPLEX;
	SPI2.SPIConfig.SPI_clockSpeed = SPI_CLK_SPEED_DIV8;				// Generates SCK of 2 MHz
	SPI2.SPIConfig.SPI_DFF = SPI_DFF_8BIT;
	SPI2.SPIConfig.SPI_CPOL = SPI_CPOL_0;
	SPI2.SPIConfig.SPI_CPHA = SPI_CPHA_0;
	SPI2.SPIConfig.SPI_SSM = SPI_SSM_EN;
	SPI2.SPIConfig.SPI_SSI = SPI_SSI_HIGH;
	SPI2.SPIConfig.SPI_SSOE = SET;

	SPI_Init(&SPI2);
}


int main(void)
{
	char userData[] = "Hello World";

	SPI2_GPIOInit();												// Initializes the GPIO pins as SPI2 peripheral
	SPI2_init();													// Initializes the SPI2 peripheral
	SPI_PeripheralControl(pSPI2, ENABLE);							// Enable SPI2 peripheral

	SPI_sendData(pSPI2, (uint8_t *)userData, strlen(userData));		// Send User Data

	while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));					// Check whether SPI is busy
	SPI_PeripheralControl(pSPI2, DISABLE);							// Disable SPI2 peripheral

	while(1);
	return 0;
}

