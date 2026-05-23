/*
 * stm32f411xx_rcc_driver.c
 *
 *  Created on: Nov 30, 2025
 *      Author: BHARGAV SAIKIA
 */

#include "stm32f411xx_rcc_driver.h"

uint16_t AHB_prescaler[9] = {1, 2, 4, 8, 16, 64, 128, 256, 512};
uint8_t APBx_prescaler[5] = {1, 2, 4, 8, 16};

uint32_t RCC_getPLLOutputClk(void)
{
	// Not implemented as of now
	uint32_t PLL_Clk = 0;

	return PLL_Clk;
}

uint32_t RCC_GetABP1ClkValue(void)
{
	uint8_t clkSource, AHBp_bits, APB1p_bits, APB1p;
	uint16_t AHBp;
	uint32_t systemClk, APB1_clk;

	/*
	 * Determine the Clock source by extracting bit SWS1 and SWS0 of RCC_CFGR register
	 */
	clkSource = (pRCC->CFGR >> 2) & 0x3;

	if(clkSource == 0)
	{
		systemClk = 16000000;
	}
	else if(clkSource == 1)
	{
		systemClk = 8000000;
	}
	else if(clkSource == 2)
	{
		systemClk = RCC_getPLLOutputClk();
	}

	/*
	 * Determine AHBx bus Pre-scaler
	 */
	AHBp_bits = (pRCC->CFGR >> 4) & 0xF;

	if(AHBp_bits == 0)
	{
		AHBp = AHB_prescaler[0];
	}
	else if(AHBp_bits >= 8)
	{
		AHBp = AHB_prescaler[AHBp_bits - 7];
	}

	/*
     * Determine APB1 bus Pre-scaler
     */
	APB1p_bits = (pRCC->CFGR >> 10) & 0x7;

	if(APB1p_bits == 0)
	{
		APB1p = APBx_prescaler[0];
	}
	else if(APB1p_bits >= 4)
	{
		APB1p = APBx_prescaler[APB1p_bits - 3];
	}

	APB1_clk = (systemClk/AHBp)/APB1p;

	return APB1_clk;
}

uint32_t RCC_GetABP2ClkValue(void)
{
	uint8_t clkSource, AHBp_bits, APB2p_bits, APB2p;
	uint16_t AHBp;
	uint32_t systemClk, APB2_clk;

	/*
	 * Determine the Clock source by extracting bit SWS1 and SWS0 of RCC_CFGR register
	 */
	clkSource = (pRCC->CFGR >> 2) & 0x3;

	if(clkSource == 0)
	{
		systemClk = 16000000;
	}
	else if(clkSource == 1)
	{
		systemClk = 8000000;
	}
	else if(clkSource == 2)
	{
		systemClk = RCC_getPLLOutputClk();
	}

	/*
	 * Determine AHBx bus Pre-scaler
	 */
	AHBp_bits = (pRCC->CFGR >> 4) & 0xF;

	if(AHBp_bits == 0)
	{
		AHBp = AHB_prescaler[0];
	}
	else if(AHBp_bits >= 8)
	{
		AHBp = AHB_prescaler[AHBp_bits - 7];
	}

	/*
     * Determine APB2 bus Pre-scaler
     */
	APB2p_bits = (pRCC->CFGR >> 13) & 0x7;

	if(APB2p_bits == 0)
	{
		APB2p = APBx_prescaler[0];
	}
	else if(APB2p_bits >= 4)
	{
		APB2p = APBx_prescaler[APB2p_bits - 3];
	}

	APB2_clk = (systemClk/AHBp)/APB2p;

	return APB2_clk;
}
