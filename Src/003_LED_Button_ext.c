/*
 * 003_LED_Button_ext.c
 *
 *  Created on: Jun 29, 2024
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx.h>

void delay(void)
{
	for(uint32_t i=0; i<500000; i++);
}

int main()
{
	GPIO_Handle_t GpioLED, GPIOBtn;
	GpioLED.pGPIOx = pGPIOA;
	GpioLED.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN8;
	GpioLED.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_OUT;
	GpioLED.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_PP;
	GpioLED.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GpioLED.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;

	GPIO_Init(&GpioLED);																// Initialize the GPIO pin


	GPIOBtn.pGPIOx = pGPIOB;
	GPIOBtn.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN12;
	GPIOBtn.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_pinConfig.GPIO_pinPUPD = GPIO_PIN_PU;

	GPIO_Init(&GPIOBtn);

	while(1)
	{
		if(!GPIO_readFromPin(pGPIOB, GPIO_PIN12))										// True if Button is pressed
		{
//			GpioLED.pGPIOx->ODR ^= (1 << GpioLED.GPIO_pinConfig.GPIO_pinNumber);		Try this practically.
			GPIO_togglePin(pGPIOA, GPIO_PIN8);
			delay();
		}
	}
}
