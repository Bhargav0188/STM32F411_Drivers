/*
 * 009_SPI_message_rcv_IRQ.c
 *
 *  Created on: Jul 7, 2024
 *      Author: BHARGAV SAIKIA
 */

/* Include library files */
#include <stdio.h>
#include <string.h>
#include <stm32f411xx.h>

/* Define Macros */
#define MAX_LEN 500

/* Define Global variables */
SPI_Handle_t SPI2handle;

char rcv_Buffer[MAX_LEN];
volatile char readByte		= 0x00;
volatile uint8_t rcvStop	= 0;

/* This flag will be set in the interrupt handler of the Arduino Interrupt GPIO */
volatile uint8_t dataAvailable = 0;

void delay(void)
{
	for(int i = 0; i < 250000; i++);
}

/*
 * PB12 --> SPI2_NSS
 * PB13 --> SPI2_SCK
 * PB14 --> SPI2_MISO
 * PB15 --> SPI2_MOSI
 * Alternate Function Mode --> AF05
 */

/*
 * Function to Initialize SPI2 pins
 */
void SPI2_GpioInit(void)
{
	GPIO_Handle_t SPI2GpioPins;

	SPI2GpioPins.pGPIOx = pGPIOB;
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinMode	= GPIO_MODE_ALTFN;
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinAltFunc = GPIO_PIN_ALTFN5;
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinType	= GPIO_OP_TYPE_PP;
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinSpeed	= GPIO_SPEED_FAST;
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinPUPD	= GPIO_NO_PUPD;

	/*
	 * Configure NSS
	 */
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinNumber	= GPIO_PIN12;
	GPIO_Init(&SPI2GpioPins);

	/*
	 * Configure SCLK
	 */
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinNumber	= GPIO_PIN13;
	GPIO_Init(&SPI2GpioPins);

	/*
	 * Configure MISO
	 */
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinNumber	= GPIO_PIN14;
	GPIO_Init(&SPI2GpioPins);

	/*
	 * Configure MOSI
	 */
	SPI2GpioPins.GPIO_pinConfig.GPIO_pinNumber	= GPIO_PIN15;
	GPIO_Init(&SPI2GpioPins);
}


/*
 * Function to Initialize SPI2 Peripheral
 */
void SPI2_Init(void)
{
	SPI2handle.pSPIx = pSPI2;
	SPI2handle.SPIConfig.SPI_deviceMode	= SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_clockSpeed	= SPI_CLK_SPEED_DIV8;
	SPI2handle.SPIConfig.SPI_busConfig	= SPI_FULL_DUPLEX;
	SPI2handle.SPIConfig.SPI_CPOL		= SPI_CPOL_0;
	SPI2handle.SPIConfig.SPI_CPHA		= SPI_CPHA_0;
	SPI2handle.SPIConfig.SPI_DFF		= SPI_DFF_8BIT;
	SPI2handle.SPIConfig.SPI_SSM		= SPI_SSM_DI;
	SPI2handle.SPIConfig.SPI_SSOE		= SPI_SSOE_EN;
	SPI2handle.SPIConfig.SPI_SSI		= SPI_SSI_DI;

	SPI_Init(&SPI2handle);
}

/*
 * This function initializes the GPIO pin PD6 over which SPI peripheral issues data available interrupt
 */
void slave_INT_GPIO_Init(void)
{
	GPIO_Handle_t SPIIntPin;
	SPIIntPin.pGPIOx						 = pGPIOD;
	SPIIntPin.GPIO_pinConfig.GPIO_pinNumber	 = GPIO_PIN6;
	SPIIntPin.GPIO_pinConfig.GPIO_pinMode	 = GPIO_MODE_IT_FT;
	SPIIntPin.GPIO_pinConfig.GPIO_pinAltFunc = GPIO_PIN_ALTFN0;
	SPIIntPin.GPIO_pinConfig.GPIO_pinSpeed	 = GPIO_SPEED_LOW;
	SPIIntPin.GPIO_pinConfig.GPIO_pinPUPD	 = GPIO_NO_PUPD;
	SPIIntPin.GPIO_pinConfig.GPIO_pinType	 = GPIO_OP_TYPE_OD;

	GPIO_Init(&SPIIntPin);
	GPIO_IRQ_interruptConfig(IRQ_NO_EXTI5_9, ENABLE);
	GPIO_IRQ_priorityConfig(IRQ_NO_EXTI5_9, NVIC_IRQ_PR15);
}

int main(void)
{
	/*
	 * Use a dummy byte to send while receiving data through SPI
	 */
	uint8_t dummyByte = 0x00;

	/*
	 *
	 */
	slave_INT_GPIO_Init();

	/*
	 * Initialize the SPI pins
	 */
	SPI2_GpioInit();

	/*
	 * Initialize SPI peripheral
	 */
	SPI2_Init();

	SPI_IRQInterruptConfig(IRQ_NO_SPI2, ENABLE);

	while(1)
	{
		rcvStop = 0;

		/*
		 * Wait till data available interrupt occurs through GPIO pin
		 */
		while(!dataAvailable);

		GPIO_IRQ_interruptConfig(IRQ_NO_EXTI5_9, DISABLE);

		/*
		 * Enable SPI2 peripheral
		 */
		SPI_PeripheralControl(pSPI2, ENABLE);

		while(!rcvStop)
		{
			/*
			 * Fetch data from SPI peripheral byte by byte in Interrupt mode
			 */
			while(SPI_sendData_IRQ(&SPI2handle, &dummyByte, 1) == SPI_BUSY_TX);
			while(SPI_receiveData_IRQ(&SPI2handle, (uint8_t *)&readByte, 1) == SPI_BUSY_RX);
		}

		/*
		 * Confirm SPI is not busy before disabling the SPI2 peripheral
		 */
		while(SPI_getFlagStatus(pSPI2, SPI_BSY_FLAG));

		/*
		 * Disable the SPI2 peripheral
		 */
		SPI_PeripheralControl(pSPI2, DISABLE);

		printf("Received data = %s\n", rcv_Buffer);

		dataAvailable = 0;

		GPIO_IRQ_interruptConfig(IRQ_NO_EXTI5_9, ENABLE);
	}

	return 0;
}

/*
 * This SPI IRQ Handler executes when a byte is received from Arduino over SPI
 */
void SPI2_IRQHandler(void)
{
	SPI_IRQHandling(&SPI2handle);
}

/*
 * SPI2 Event Callback
 */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEvent)
{
	static uint32_t i =0;
	/*
	 * In the event 'SPI_EVENT_RX_CMPLT' copy data into rcv_Buffer.
	 * '\0' indicates end of message (rcvStop = 1)
	 */
	if(AppEvent == SPI_EVENT_RX_CMPLT)
	{
		rcv_Buffer[i++] = readByte;
		if(readByte == '\0' || (i == MAX_LEN))
		{
			rcvStop = 1;
			/*
			 * Insert Null character
			 */
			rcv_Buffer[i-1] = '\0';
			i = 0;
		}
	}
}

/*
 * Slave data available interrupt handler
 */
void EXTI9_5_IRQHandler(void)
{
	GPIO_IRQhandle(GPIO_PIN6);
	dataAvailable = 1;
}

