/*
 * stm32f411xx_spi_driver.c
 *
 *  Created on: Jun 24, 2024
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx_spi_driver.h>

/*
 * Some private helper functions prototypes
 */

static void SPIl_TXE_IRQhandle(SPI_Handle_t *pSPIHandle);
static void SPIl_RXNE_IRQhandle(SPI_Handle_t *pSPIHandle);
static void SPIl_OVR_IRQhandle(SPI_Handle_t *pSPIHandle);

/*
 * Peripheral clock setup
 */

void SPI_PCLK_Control(SPI_regDef_t *pSPIx, uint8_t ENorDI)
{
 	if(ENorDI == ENABLE)
 	{
 		if(pSPIx == pSPI1)
 		{
 			SPI1_PCLK_EN();
		}
		else if(pSPIx == pSPI2)
 		{
 			SPI2_PCLK_EN();
		}
		else if(pSPIx == pSPI3)
 		{
 			SPI3_PCLK_EN();
 		}
	}
	else
	{
		if(pSPIx == pSPI1)
 		{
 			SPI1_PCLK_DI();
		}
		else if(pSPIx == pSPI2)
 		{
 			SPI2_PCLK_DI();
		}
		else if(pSPIx == pSPI3)
 		{
 			SPI3_PCLK_DI();
		}
	}
}

/*
 * SPI init and de-init
 */

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
 	uint32_t temp = 0;

 	// Enable SPI peripheral clock
 	SPI_PCLK_Control(pSPIHandle->pSPIx, ENABLE);

 	// Configure Device Mode
 	temp |= (pSPIHandle->SPIConfig.SPI_deviceMode << SPI_CR1_MSTR);

 	// Configure BUS as Full-Duplex, Half_Duplex, Simplex
 	if((pSPIHandle->SPIConfig.SPI_busConfig) == SPI_FULL_DUPLEX)
 	{
 		//BIDIMODE and RXONLY should be cleared
 		temp &= ~(1<<SPI_CR1_BIDIMODE);
 		temp &= ~(1<<SPI_CR1_RXONLY);
	}
	else if((pSPIHandle->SPIConfig.SPI_busConfig) == SPI_HALF_DUPLEX)
	{
		//BIDIMODE should be set
		temp |= (1<<SPI_CR1_BIDIMODE);
	}
	else if((pSPIHandle->SPIConfig.SPI_busConfig) == SPI_SIMPLEX_RX_ONLY)
	{
		//BIDIMODE should be cleared. RXONLY should be set
		temp &= ~(1<<SPI_CR1_BIDIMODE);
 		temp |= (1<<SPI_CR1_RXONLY);
	}

	// Configure SPI Clock speed
	temp |= ((pSPIHandle->SPIConfig.SPI_clockSpeed) << SPI_CR1_BR);

	// Configure DATA Frame Format
	temp |= ((pSPIHandle->SPIConfig.SPI_DFF) << SPI_CR1_DFF);

	// Configure Clock Polarity
	temp |= ((pSPIHandle->SPIConfig.SPI_CPOL) << SPI_CR1_CPOL);

	// Configure Clock Phase
	temp |= ((pSPIHandle->SPIConfig.SPI_CPHA) << SPI_CR1_CPHA);

	// Configure Software Slave Management
	temp |= ((pSPIHandle->SPIConfig.SPI_SSM) << SPI_CR1_SSM);

	// Configure Internal Slave Select
	temp |= ((pSPIHandle->SPIConfig.SPI_SSI) << SPI_CR1_SSI);

	// Write configuration parameters to CR1 register
	pSPIHandle->pSPIx->CR1 = temp;

	// Configure Slave Select Output Enable
	temp = ((pSPIHandle->SPIConfig.SPI_SSOE) << SPI_CR2_SSOE);
	pSPIHandle->pSPIx->CR2 = temp;
}

void SPI_DeInit(SPI_regDef_t *pSPIx)
{
 	if(pSPIx == pSPI1)
	{
		SPI1_REG_RESET();
	}
	else if(pSPIx == pSPI2)
	{
		SPI2_REG_RESET();
	}
	else if(pSPIx == pSPI3)
	{
		SPI3_REG_RESET();
	}
}

/*
 * SPI data transmission
 */

void SPI_sendData(SPI_regDef_t *pSPIx, uint8_t *pTXbuffer, uint32_t len)
{
  	// Blocking method
	while(len > 0)
	{
		// 1. Wait until TXE flag is set
		while(SPI_getFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
		// while(!SPI_getFlagStatus(pSPIx, SPI_TXE_FLAG));

		// 2. Check DFF bit of CR1
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			// 16-bit DFF
			pSPIx->DR = *((uint16_t *)pTXbuffer);
			(uint16_t *)pTXbuffer++;
			len--;
			len--;
		}
		else
		{
			// 8-bit DFF
			pSPIx->DR = *pTXbuffer;
			pTXbuffer++;
			len--;
		}
	}
}

void SPI_receiveData(SPI_regDef_t *pSPIx, uint8_t *pRXbuffer, uint32_t len)
{
	// Blocking method
  	while(len > 0)
  	{
  		// 1. Wait untill RXNE flag is set
  		while(SPI_getFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);
  		// while(!SPI_getFlagStatus(pSPIx, SPI_RXNE_FLAG));

  		// 2. Check DFF bit of CR1
  		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			// 16-bit DFF
			*((uint16_t *)pRXbuffer) = pSPIx->DR;
			(uint16_t *)pRXbuffer++;
			len--;
			len--;
		}
		else
		{
			// 8-bit DFF
			*pRXbuffer = pSPIx->DR;
			pRXbuffer++;
			len--;
		}
	}
}

uint8_t SPI_sendData_IRQ(SPI_Handle_t *pSPIHandle, uint8_t *pTXbuffer, uint32_t len)
{
	uint8_t state = pSPIHandle->TxState;

	if(state != SPI_BUSY_TX)
	{
		// 1. Save the TX buffer address and Length information in some global variable
		pSPIHandle->pTxBuffer = pTXbuffer;
		pSPIHandle->TxLen = len;

		// 2. Mark the SPI state as Busy in transmission such that other code cannot take the same SPI peripheral until TX is over
		pSPIHandle->TxState = SPI_BUSY_TX;

		// 3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in Status Register
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);

		// 4. Data transmission will be handled by the ISR code
	}
	return state;
}

uint8_t SPI_receiveData_IRQ(SPI_Handle_t *pSPIHandle, uint8_t *pRXbuffer, uint32_t len)
{
	uint8_t state = pSPIHandle->RxState;

	if(state != SPI_BUSY_RX)
	{
		// 1. Save the TX buffer address and Length information in some global variable
		pSPIHandle->pRxBuffer = pRXbuffer;
		pSPIHandle->RxLen = len;

		// 2. Mark the SPI state as Busy in transmission such that other code cannot take the same SPI peripheral until TX is over
		pSPIHandle->RxState = SPI_BUSY_RX;

		// 3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in Status Register
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);

		// 4. Data transmission will be handled by the ISR code
	}
	return state;
}

/*
* SPI IRQ configuration and ISR handling
*/

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI)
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

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// Determine IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NUM_PR_BITS);

	*(NVIC_IPR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}

void SPI_IRQHandling(SPI_Handle_t *pSPIHandle)
{
	// Determine source of interrupt
	uint8_t temp1, temp2;

	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_TXE);		// Check for TXE
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);	// Check for TXEIE
	if(temp1 && temp2)
	{
		// Handle TXE
		SPIl_TXE_IRQhandle(pSPIHandle);
	}

	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_RXNE);		// Check for RXNE
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);	// Check for RXNEIE
	if(temp1 && temp2)
	{
		// Handle RXNE
		SPIl_RXNE_IRQhandle(pSPIHandle);
	}

	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_OVR);		// Check for OVR
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);	// Check for ERRIE
	if(temp1 && temp2)
	{
		// Handle OVR
		SPIl_OVR_IRQhandle(pSPIHandle);
	}
}

__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t event)
{
	// This is a weak implementation. User application may override this

}

uint8_t SPI_getFlagStatus(SPI_regDef_t *pSPIx, uint32_t flagName)
{
  	if(pSPIx->SR & flagName)
  	{
  		return FLAG_SET;
	}
	return FLAG_RESET;
}

void SPI_PeripheralControl(SPI_regDef_t *pSPIx, uint8_t ENorDI)
{
  	if(ENorDI == ENABLE)
  	{
  		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}

void SPI_clearOVR(SPI_regDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;
}

void SPI_closeTX(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;
}

void SPI_closeRX(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}

/*
 * Some local helper functions implementation
 */

static void SPIl_TXE_IRQhandle(SPI_Handle_t *pSPIHandle)
{
	// Check DFF bit of CR1
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// 16-bit DFF
		pSPIHandle->pSPIx->DR = *((uint16_t *)pSPIHandle->pTxBuffer);
	    (uint16_t *)pSPIHandle->pTxBuffer++;
	    pSPIHandle->TxLen--;
	    pSPIHandle->TxLen--;
	}
	else
	{
		// 8-bit DFF
		pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
		pSPIHandle->pTxBuffer++;
		pSPIHandle->TxLen--;
	}

	// Close SPI transaction if all bytes are sent and inform the application
	if(!pSPIHandle->TxLen)
	{
		// Close the SPI Transmission
		SPI_closeTX(pSPIHandle);

		// Inform the application
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);
	}
}

static void SPIl_RXNE_IRQhandle(SPI_Handle_t *pSPIHandle)
{
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// 16-bit DFF
		*((uint16_t *)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
		(uint16_t *)pSPIHandle->pRxBuffer++;
		pSPIHandle->RxLen--;
		pSPIHandle->RxLen--;
	}
	else
	{
		// 8-bit DFF
		*pSPIHandle->pRxBuffer = pSPIHandle->pSPIx->DR;
		pSPIHandle->pRxBuffer++;
		pSPIHandle->RxLen--;
	}

	// Close SPI transaction if all bytes are sent and inform the application
	if(!pSPIHandle->RxLen)
	{
		// Close the SPI Reception
		SPI_closeRX(pSPIHandle);

		// Inform the application
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_RX_CMPLT);
	}
}

static void SPIl_OVR_IRQhandle(SPI_Handle_t *pSPIHandle)
{
	// 1. Clear the OVR flag if SPI state is not busy
	if(pSPIHandle->TxState != SPI_BUSY_TX)
	{
		SPI_clearOVR(pSPIHandle->pSPIx);
	}

	// 2. Inform the application
	SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);
}
