/*
 * stm32f411xx_gpio.c
 *
 *  Created on: Jun 17, 2024
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx_gpio_driver.h>

/*
 * GPIO Clock setup
 */

/*****************************************************************************************
@fn - GPIO_PCLK_Control
@descripion - This function Enables or Disables Clock for the given GPIO port
@param[in] - Base address of the GPIO peripheral
@param[in] - ENABLE or DISABLE macros
@param[in] - None
@return - None
@note - None
*/
void GPIO_PCLK_Control(GPIO_regDef_t *pGPIOx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(pGPIOx == pGPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == pGPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == pGPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == pGPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == pGPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == pGPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}
	else
	{
		if(pGPIOx == pGPIOA)
		{
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == pGPIOB)
		{
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx == pGPIOC)
		{
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == pGPIOD)
		{
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == pGPIOE)
		{
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == pGPIOH)
		{
			GPIOH_PCLK_DI();
		}
	}
}

/*
 * GPIO Init and DeInit to Default setting
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle) 							// Initializes a pin of a GPIO port
{
	uint32_t temp = 0;

	// Enable GPIO peripheral clock
	GPIO_PCLK_Control(pGPIOHandle->pGPIOx, ENABLE);

	// Setting Mode of the GPIO pin
	if(pGPIOHandle->GPIO_pinConfig.GPIO_pinMode <= GPIO_MODE_ANALOG)												// If Mode is non-interrupt
	{
		temp = ((pGPIOHandle->GPIO_pinConfig.GPIO_pinMode) << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));						// Clearing bit positions
		pGPIOHandle->pGPIOx->MODER |= temp;																			// Writing value to bit positions
		temp = 0;
	}
	else
	{
		// 1. Setting Mode to Input
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));

		// 2. Configure FTSR/RTSR
		switch(pGPIOHandle->GPIO_pinConfig.GPIO_pinMode)
		{

			case GPIO_MODE_IT_RT:
				// Set RTSR bit and clear corresponding FTSR bit
				pEXTI->RTSR |= (1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				pEXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				break;

			case GPIO_MODE_IT_FT:
				// Configure the FTSR
				pEXTI->FTSR |= (1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				pEXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				break;

			case GPIO_MODE_IT_RFT:
				// Configure the both RTSR and FTSR
				pEXTI->RTSR |= (1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				pEXTI->FTSR |= (1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
				break;
		}

		// 3. Configure the GPIO port selection in SYSCFG_EXTICR
		uint8_t CRreg = pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber / 4;
		uint8_t bitPos = (pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber % 4) * 4;
		uint8_t portCode = GPIO_to_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();

		pSYSCFG->EXTICR[CRreg] = portCode << bitPos;

		// 4. Enable the Interrupt Mask for interrupt delivery
		pEXTI->IMR |= (1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
	}

	// Setting Output Type of the GPIO pin
	temp = ((pGPIOHandle->GPIO_pinConfig.GPIO_pinType) << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber);							// Clearing bit positions
	pGPIOHandle->pGPIOx->OTYPER |= temp;																			// Writing value to bit positions
	temp = 0;

	// Setting Speed of the GPIO pin
	temp = ((pGPIOHandle->GPIO_pinConfig.GPIO_pinSpeed) << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));						// Clearing bit positions
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;																			// Writing value to bit positions
	temp = 0;

	// Setting PUPD of the GPIO pin
	temp = ((pGPIOHandle->GPIO_pinConfig.GPIO_pinPUPD) << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << (2*pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber));							// Clearing bit positions
	pGPIOHandle->pGPIOx->PUPDR |= temp;																				// Writing value to bit positions
	temp = 0;

	// Setting ALT FUNC. of the GPIO pin
	if(pGPIOHandle->GPIO_pinConfig.GPIO_pinMode == GPIO_MODE_ALTFN)
	{
		uint8_t temp2;
		temp2 = pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber % 8;
		if(pGPIOHandle->GPIO_pinConfig.GPIO_pinNumber <= GPIO_PIN7)
		{
			pGPIOHandle->pGPIOx->AFRL &= ~(0xF << (4*temp2));														// Clearing bit positions
			pGPIOHandle->pGPIOx->AFRL |= (pGPIOHandle->GPIO_pinConfig.GPIO_pinAltFunc << (4*temp2));				// Writing value to bit positions
		}
		else
		{
			pGPIOHandle->pGPIOx->AFRH &= ~(0xF << (4*temp2));														// Clearing bit positions
			pGPIOHandle->pGPIOx->AFRH |= (pGPIOHandle->GPIO_pinConfig.GPIO_pinAltFunc << (4*temp2));				// Writing value to bit positions
		}
	}

}

void GPIO_DeInit(GPIO_regDef_t *pGPIOx) 										// Resets a GPIO port to its default state
{
	if(pGPIOx == pGPIOA)
	{
		GPIOA_REG_RESET();
	}
	else if(pGPIOx == pGPIOB)
	{
		GPIOB_REG_RESET();
	}
	else if(pGPIOx == pGPIOC)
	{
		GPIOC_REG_RESET();
	}
	else if(pGPIOx == pGPIOD)
	{
		GPIOD_REG_RESET();
	}
	else if(pGPIOx == pGPIOE)
	{
		GPIOE_REG_RESET();
	}
	else if(pGPIOx == pGPIOH)
	{
		GPIOH_REG_RESET();
	}
}

/*
 * GPIO Read/Write
 */
uint8_t GPIO_readFromPin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber) 				// Read value of a pin of a GPIO port
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> pinNumber) & 0x00000001);
	return value;
}
uint16_t GPIO_readFromPort(GPIO_regDef_t *pGPIOx) 								// Read data from a port
{
	uint16_t data;
	data = (uint16_t)pGPIOx->IDR;
	return data;
}
void GPIO_writeToPin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber, uint8_t value) 	// Write value to a pin of a GPIO port
{
	if(value == GPIO_PIN_SET)
	{
		pGPIOx->ODR |= (1 << pinNumber); 										// Write HIGH to the bit corresponding to pin number
	}
	else
	{
		pGPIOx->ODR &= ~(1 << pinNumber); 										// Write LOW to the bit corresponding to pin number
	}
}
void GPIO_writeToPort(GPIO_regDef_t *pGPIOx, uint16_t value) 					// Write data to a GPIO port
{
	pGPIOx->ODR = value;
}
void GPIO_togglePin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber) 					// Toggle a pin of a GPIO port
{
	pGPIOx->ODR ^= (1 << pinNumber);
}

/*
 * GPIO ISR Handling
 */
void GPIO_IRQ_interruptConfig(uint8_t IRQNumber, uint8_t ENorDI) 				// Configures Interrupt
{
	if(ENorDI == ENABLE)
	{
		// Enable Interrupt through ISER register
		if(IRQNumber <= 31)
		{
			// Program ISER0 register
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber <= 63)
		{
			// Program ISER1 register
			*NVIC_ISER1 |= (1 << IRQNumber % 32);
		}
		else if(IRQNumber > 63 && IRQNumber <= 95)
		{
			// Program ISER2 register
			*NVIC_ISER2 |= (1 << IRQNumber % 32);
		}
	}
	else
	{
		// Disable Interrupt through ICER register
		if(IRQNumber <= 31)
		{
			// Program ICER0 register
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber <= 63)
		{
			// Program ICER1 register
			*NVIC_ICER1 |= (1 << IRQNumber % 32);
		}
		else if(IRQNumber > 63 && IRQNumber <= 95)
		{
			// Program ICER2 register
			*NVIC_ICER2 |= (1 << IRQNumber % 32);
		}
	}
}

void GPIO_IRQ_priorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// Determine IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NUM_PR_BITS);

	*(NVIC_IPR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}

void GPIO_IRQhandle(uint8_t pinNumber) 											// Handles Interrupt from a pin
{
	// Clear the EXTI pending register bit corresponding to the pin number
	if(pEXTI->PR & (1 << pinNumber))												// If interrupt has occurred
	{
		pEXTI->PR |= (1 << pinNumber);												// Clear the bit by writing 1
	}
}
