/*
 * 004_LED_Button_IRQ.c
 *
 *  Created on: Jun 29, 2024
 *      Author: BHARGAV SAIKIA
 */

/*
 * Connect external button to PD6
 * Internal LED should be toggled whenever interrupt is triggered by button press
 * Interrupt should be triggered during falling edge of button press
 */

#include <stm32f411xx.h>
#include <string.h>					// Required for memset() function

void delay(void)
{
	for(uint32_t i=0; i<250000; i++);
}

int main()
{
	GPIO_Handle_t GpioLED, GPIOBtn;
	// Clear all member of these local structure objects to 0
	memset(&GpioLED, 0, sizeof(GpioLED));
	memset(&GPIOBtn, 0, sizeof(GPIOBtn));

	GpioLED.pGPIOx = pGPIOD;
	GpioLED.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN13;
	GpioLED.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_OUT;
	GpioLED.GPIO_pinConfig.GPIO_pinType = GPIO_OP_TYPE_PP;
	GpioLED.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GpioLED.GPIO_pinConfig.GPIO_pinPUPD = GPIO_NO_PUPD;

	GPIO_Init(&GpioLED);											// Initialize the GPIO LED pin


	GPIOBtn.pGPIOx = pGPIOD;										// Change to pGPIOA if onboard Push button is used
	GPIOBtn.GPIO_pinConfig.GPIO_pinNumber = GPIO_PIN6;				// Change to GPIO_PIN0 if onboard Push button is used
	GPIOBtn.GPIO_pinConfig.GPIO_pinMode = GPIO_MODE_IT_FT;			// Change to GPIO_MODE_IT_RT if onboard Push button is used
	GPIOBtn.GPIO_pinConfig.GPIO_pinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_pinConfig.GPIO_pinPUPD = GPIO_PIN_PU;				// Change to GPIO_PIN_PD if onboard Push button is used

	GPIO_Init(&GPIOBtn);

	// IRQ Configurations
	GPIO_IRQ_priorityConfig(IRQ_NO_EXTI5_9, NVIC_IRQ_PR15);			// Change to IRQ_NO_EXTI0 if onboard Push button is used
	GPIO_IRQ_interruptConfig(IRQ_NO_EXTI5_9, ENABLE);				// Change to IRQ_NO_EXTI0 if onboard Push button is used

	while(1);
}

/*
void EXTI0_IRQHandler(void)				// Use if onboard Push button is used
{
	GPIO_IRQhandle(GPIO_PIN0);
	GPIO_togglePin(pGPIOD, GPIO_PIN13);
	delay();
}
*/

void EXTI9_5_IRQHandler(void)				// Use if external Push button is used connected to PD5
{
	delay();
	GPIO_IRQhandle(GPIO_PIN6);
	GPIO_togglePin(pGPIOD, GPIO_PIN13);
}
