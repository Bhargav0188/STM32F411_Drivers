/*
 * stm32f411xx_rcc_driver.h
 *
 *  Created on: Nov 30, 2025
 *      Author: BHARGAV SAIKIA
 */

#ifndef INC_STM32F411XX_RCC_DRIVER_H_
#define INC_STM32F411XX_RCC_DRIVER_H_

#include "stm32f411xx.h"

/******************************************************************************
 * RCC driver APIs
 ******************************************************************************/

uint32_t RCC_getPLLOutputClk(void);
uint32_t RCC_GetABP1ClkValue(void);
uint32_t RCC_GetABP2ClkValue(void);

#endif /* INC_STM32F411XX_RCC_DRIVER_H_ */
