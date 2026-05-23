/*
 * 002_LEDtoggle_OD.c
 *
 *  Created on: Jun 24, 2024
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx.h>

// Delay function
void delay(uint32_t millisecond)
{
	for(uint32_t i=0; i < millisecond*1140; i++);
}

int main(void)
{
	GPIO_Handle_t GpioLED;
	GpioLED.pGPIOx = pGPIOD;
	GpioLED.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN15;
	GpioLED.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_OUT;
	GpioLED.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_OD;
	GpioLED.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GpioLED.GPIO_pinConfig.GPIO_pinPUPD = GPIO_PIN_PU;

	/*
	 * Enable clock for the GPIO port
	 */
//	GPIOD_PCLK_EN();						// Try this practically. Internally calls -> GPIOD_PCLK_EN();
	GPIO_PCLK_Control(pGPIOD, ENABLE);

	/*
	 * Initialize the GPIO pin
	 */

	GPIO_Init(&GpioLED);



	while(1)
	{
//		GpioLED.pGPIOx->ODR ^= (1 << GpioLED.GPIO_pinConfig.GPIO_pinNumber);					// Tried practically. This also works.
		GPIO_togglePin(pGPIOD, GPIO_PIN15);
		delay();
	}
}
