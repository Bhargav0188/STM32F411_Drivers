/*
 * stm32f411xx_gpio.h
 *
 *  Created on: Jun 17, 2024
 *      Author: BHARGAV SAIKIA
 */

#ifndef INC_STM32F411XX_GPIO_DRIVER_H_
#define INC_STM32F411XX_GPIO_DRIVER_H_

#include <stm32f411xx.h>

/*
 * This is a Configuration structure for a GPIO pin
 */

typedef struct
{
	uint8_t GPIO_pinNumber;				// Pin Number which the Handler handles - Possible values -> @GPIO_PIN_NUMBERS
	uint8_t GPIO_pinMode; 				// Pin Mode to be set for the pin - Possible values -> @GPIO_PIN_MODES
	uint8_t GPIO_pinType; 				// Output Type of the pin - Possible values -> @GPIO_PIN_TYPES
	uint8_t GPIO_pinSpeed; 				// Output Speed of the pin - Possible values -> @GPIO_PIN_SPEED
	uint8_t GPIO_pinPUPD; 				// Pull-up/Pull-down - Possible values -> @GPIO_PIN_PUPD
	uint8_t GPIO_pinAltFunc; 			// Alternate Function of the pin - Possible Alternate Function values -> @GPIO_PIN_ALTFUNC
}GPIO_pinConfig_t;

/*
 * This is a Handle structure for a GPIO pin
 */
typedef struct
{
	GPIO_regDef_t *pGPIOx; 				// This holds the base address of the GPIO port to which the pin belongs
	GPIO_pinConfig_t GPIO_pinConfig; 	// This holds the GPIO pin configuration settings
}GPIO_Handle_t;

/*
 * @GPIO_PIN_NUMBERS - Possible GPIO pin numbers
 */
#define GPIO_PIN0			0
#define GPIO_PIN1 			1
#define GPIO_PIN2 			2
#define GPIO_PIN3 			3
#define GPIO_PIN4 			4
#define GPIO_PIN5 			5
#define GPIO_PIN6 			6
#define GPIO_PIN7 			7
#define GPIO_PIN8 			8
#define GPIO_PIN9 			9
#define GPIO_PIN10 			10
#define GPIO_PIN11 			11
#define GPIO_PIN12 			12
#define GPIO_PIN13 			13
#define GPIO_PIN14 			14
#define GPIO_PIN15 			15

/*
 * @GPIO_PIN_MODES - GPIO pin possible modes
 */
#define GPIO_MODE_IN 		0
#define GPIO_MODE_OUT 		1
#define GPIO_MODE_ALTFN 	2
#define GPIO_MODE_ANALOG 	3
#define GPIO_MODE_IT_FT 	4
#define GPIO_MODE_IT_RT 	5
#define GPIO_MODE_IT_RFT 	6

/*
 * @GPIO_PIN_TYPES - GPIO pin possible output types
 */
#define GPIO_OP_TYPE_PP 	0
#define GPIO_OP_TYPE_OD 	1

/*
 * @GPIO_PIN_SPEED - GPIO pin possible output speeds
 */
#define GPIO_SPEED_LOW 		0
#define GPIO_SPEED_MED 		1
#define GPIO_SPEED_FAST 	2
#define GPIO_SPEED_HIGH 	3

/*
 * @GPIO_PIN_PUPD - GPIO pin PULL-UP/PULL-DOWN
 */
#define GPIO_NO_PUPD 		0
#define GPIO_PIN_PU 		1
#define GPIO_PIN_PD 		2

/*
 * @GPIO_PIN_ALTFUNC - Possible Alternate Function of GPIO pins
 */
#define GPIO_PIN_ALTFN0 	0
#define GPIO_PIN_ALTFN1 	1
#define GPIO_PIN_ALTFN2 	2
#define GPIO_PIN_ALTFN3 	3
#define GPIO_PIN_ALTFN4 	4
#define GPIO_PIN_ALTFN5 	5
#define GPIO_PIN_ALTFN6 	6
#define GPIO_PIN_ALTFN7 	7
#define GPIO_PIN_ALTFN8 	8
#define GPIO_PIN_ALTFN9 	9
#define GPIO_PIN_ALTFN10 	10
#define GPIO_PIN_ALTFN11 	11
#define GPIO_PIN_ALTFN12 	12
#define GPIO_PIN_ALTFN13 	13
#define GPIO_PIN_ALTFN14 	14
#define GPIO_PIN_ALTFN15 	15

/*******************************************************************************************
 * 							APIs supported by this driver
 * 					For more information on the APIs, check the function definitions
 *******************************************************************************************/

/*
 * GPIO Clock setup
 */
void GPIO_PCLK_Control(GPIO_regDef_t *pGPIOx, uint8_t ENorDI); 					// Enables or Disables Clock for a GPIO port

/*
 *  GPIO Init and DeInit to Default setting
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle); 									// Initializes a pin of a GPIO port
void GPIO_DeInit(GPIO_regDef_t *pGPIOx); 										// Resets a GPIO port to its default state

/*
 * GPIO Read/Write
 */
uint8_t GPIO_readFromPin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber); 			// Read value of a pin of a GPIO port
uint16_t GPIO_readFromPort(GPIO_regDef_t *pGPIOx); 								// Read data from a port
void GPIO_writeToPin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber, uint8_t value); 	// Write value to a pin of a GPIO port
void GPIO_writeToPort(GPIO_regDef_t *pGPIOx, uint16_t value); 					// Write data to a GPIO port
void GPIO_togglePin(GPIO_regDef_t *pGPIOx, uint8_t pinNumber); 					// Toggle a pin of a GPIO port

/*
 * GPIO ISR Handling
 */
void GPIO_IRQ_interruptConfig(uint8_t IRQNumber, uint8_t ENorDI); 				// Configures Interrupt
void GPIO_IRQ_priorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);			// Configures Interrupt Priority
void GPIO_IRQhandle(uint8_t pinNumber); 										// Handles Interrupt from a pin

#endif /* INC_STM32F411XX_GPIO_DRIVER_H_ */
