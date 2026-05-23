/*
 * stm32f411xx_usart_driver.c
 *
 *  Created on: Jan 4, 2025
 *      Author: BHARGAV SAIKIA
 */

#include<stm32f411xx_usart_driver.h>

/*
 * Define some local helper function prototypes
 */
static uint32_t USARTl_round_up(float num);
static void USARTl_SetBaudRate(USART_regDef_t *pUSARTx, uint32_t baudRate);

/********************************************************************************
 * 							USART DRIVER APIs DEFINITIONS
 ********************************************************************************/

/*
 * Peripheral Clock control (Enable or Disable)
 */
void USART_PCLK_Control(USART_regDef_t *pUSARTx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(pUSARTx == pUSART1)
		{
			USART1_PCLK_EN();
		}else if(pUSARTx == pUSART2)
		{
			USART2_PCLK_EN();
		}else if(pUSARTx == pUSART6)
		{
			USART6_PCLK_EN();
		}
	}
	else
	{
		if(pUSARTx == pUSART1)
		{
			USART1_PCLK_DI();
		}else if(pUSARTx == pUSART2)
		{
			USART2_PCLK_DI();
		}else if(pUSARTx == pUSART6)
		{
			USART6_PCLK_DI();
		}
	}
}

/*
 * USART module Init function
 */
void USART_Init(USART_Handle_t *pUSARTHandler)
{
	//Temporary variables
	uint32_t tempreg = 0;
	uint32_t baudRate = 0;

/******************************** Configuration of CR1******************************************/

	// Enable the Clock for given USART peripheral
	USART_PCLK_Control(pUSARTHandler->pUSARTx, ENABLE);

	//Enable USART TX and RX engines according to the USART_Mode configuration item
	if (pUSARTHandler->USART_Config.USART_deviceMode == USART_MODE_TX_ONLY)
	{
		// Enable the Transmitter bit field
		tempreg |= (1 << USART_CR1_TE);
	}else if (pUSARTHandler->USART_Config.USART_deviceMode == USART_MODE_RX_ONLY)
	{
		//Enable the Receiver bit field
		tempreg |= (1 << USART_CR1_RE);

	}else if (pUSARTHandler->USART_Config.USART_deviceMode == USART_MODE_TX_RX)
	{
		//Implement the code to enable the both Transmitter and Receiver bit fields
		tempreg |= ((1 << USART_CR1_TE) | (1 << USART_CR1_RE));
	}

    //Configure the Word length
	tempreg |= pUSARTHandler->USART_Config.USART_wordLen << USART_CR1_M;

    //Configuration of parity control bit fields
	if ( pUSARTHandler->USART_Config.USART_parityCtrl == USART_PARITY_DISABLE)
	{
		//Disable parity control
		tempreg &= ~(1 << USART_CR1_PCE);
	}else if (pUSARTHandler->USART_Config.USART_parityCtrl < 2 )
	{
		// Enable parity control
	    tempreg |= (1 << USART_CR1_PCE);

	    // Configure ODD or EVEN parity as per configuration
	    tempreg |= (pUSARTHandler->USART_Config.USART_parityCtrl << USART_CR1_PS);
	}

   //Program the CR1 register
	pUSARTHandler->pUSARTx->CR1 = tempreg;

/******************************** Configuration of CR2******************************************/

	tempreg = 0;

	// Configure the number of stop bits inserted during USART frame transmission
	tempreg = (pUSARTHandler->USART_Config.USART_stopBits) << USART_CR2_STOP;

	//Program the CR2 register
	pUSARTHandler->pUSARTx->CR2 = tempreg;

/******************************** Configuration of CR3******************************************/

	tempreg=0;

	//Configuration of USART hardware flow control
	if ( pUSARTHandler->USART_Config.USART_HWflowCtrl == USART_HW_FLOW_CTRL_NONE)
	{
		// Disable Hardware Flow Control
		tempreg &= ~((1 << USART_CR3_CTSE) | (1 << USART_CR3_RTSE));

	}else if (pUSARTHandler->USART_Config.USART_HWflowCtrl == USART_HW_FLOW_CTRL_CTS)
	{
		// Enable CTS flow control
		tempreg |= (1 << USART_CR3_CTSE);

	}else if (pUSARTHandler->USART_Config.USART_HWflowCtrl == USART_HW_FLOW_CTRL_RTS)
	{
		// Enable RTS flow control
		tempreg |= (1 << USART_CR3_RTSE);

	}
	else if (pUSARTHandler->USART_Config.USART_HWflowCtrl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		// Enable both CTS and RTS Flow control
		tempreg |= ((1 << USART_CR3_CTSE) | (1 << USART_CR3_RTSE));
	}


	pUSARTHandler->pUSARTx->CR3 = tempreg;

	tempreg = 0;

/******************************** Configuration of BRR(Baudrate register)******************************************/

	// Extract Baud Rate value
	baudRate = pUSARTHandler->USART_Config.USART_baudRate;

	// Set BRR register value and set Baud Rate
	USARTl_SetBaudRate(pUSARTHandler->pUSARTx, baudRate);
}

/*
 * USART module DeInit function
 */
void USART_DeInit(USART_regDef_t *pUSARTx)
{
	if(pUSARTx == pUSART1)
	{
		USART1_REG_RESET();
	}
	else if(pUSARTx == pUSART2)
	{
		USART2_REG_RESET();
	}
	else if(pUSARTx == pUSART6)
	{
		USART6_REG_RESET();
	}
}

/*
 * Data Transmit Data APIS
 */

/*********************************************************************
 * @fn      		  - USART_TransmitData
 *
 * @brief             - This API transmits one byte of User provided data
 *						over the USART peripheral in asynchronous mode
 * @param[in]         - pUSARTx: pointer to the USART instance (eg: USART1, USART2, or USART6 etc)
 * @param[in]         - pTXBuffer: pointer to the array containing data to be trasmitted
 * @param[in]         - len: number of data to be transmitted in bytes
 *
 * 						Note: if WORDLEN configured =  9-bit (register CR1.M bit = 1)
 * 						and Parity Control is disabled, then len = (number of bytes)/2
 *
 * @return            - void
 *
 * @Note              - This API removes the MSB (bit 7) of the databyte if
 * 						WORDLEN configured =  8-bit (register CR1.M bit = 0)
 * 						and Parity Control is enabled.
 *
 * 					  - This API removes the MSB (bit 8) of the databyte if
 * 					  	WORDLEN configured =  9-bit (register CR1.M bit = 1)
 * 						and Parity Control is enabled.
 *
 * 					  - if WORDLEN configured =  9-bit (register CR1.M bit = 1)
 * 						and Parity Control is disabled, then the maximum value
 * 						that can be transmitted is 9-bit i.e 0x01FF. So input
 * 						buffer needs to be filled as [0x01, 0xFF] and len = 1
 */

void USART_TransmitData(USART_regDef_t *pUSARTx, uint8_t *pTXBuffer, uint32_t len)
{
	while(len)
	{
		/* Wait until the TXE bit is set */
		while(!USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE));

		/* Check if parity control bit is enabled */
		if(pUSARTx->CR1 & (1 << USART_CR1_PCE))
		{
			/* Parity control bit is enabled. MSb is replaced by parity bit. */

			/* Transmit 8-bit data by copying to to DR irrespective of WORDLEN = 8-bit or 9-bit */
			pUSARTx->DR = *((uint8_t *)pTXBuffer);
			pTXBuffer++;
			len--;
		}
		else
		{
			/* Parity control bit is disabled */
			/* Check if word length is 9-bit */
			if((pUSARTx->CR1 & (1 << USART_CR1_M)))
			{
				/* Word length is 9-bit */
				pUSARTx->DR = *((uint16_t *)pTXBuffer) & 0x01FF;
				(uint16_t *)pTXBuffer++;
			}
			else
			{
				/* Word length is 8-bit */
				pUSARTx->DR = *((uint8_t *)pTXBuffer);
				pTXBuffer++;
			}
			len--;
		}
	}
	/* wait till transmission is complete, i.e. register STATUS.TC = 1 */
	while(! USART_GetFlagStatus(pUSARTx,USART_FLAG_TC));
}

void USART_ReceiveData(USART_regDef_t *pUSARTx, uint8_t *pRXBuffer, uint32_t len)
{
	while(len)
	{
		/* Wait until the RXNE bit is set */
		while(!USART_GetFlagStatus(pUSARTx, USART_FLAG_RXNE));

		/* Check if word length is 9-bit */
		if(pUSARTx->CR1 & (1 << USART_CR1_M))
		{
			/* Check if parity control bit is enabled */
			if(pUSARTx->CR1 & (1 << USART_CR1_PCE))
			{
				/**
				 * Word-Len = 9 bit.
				 * Parity control bit is enabled. MSb is replaced by parity bit.
				 * Receive 8-bit data in DR
				 */
				*pRXBuffer = (pUSARTx->DR) & 0xFF;
				pRXBuffer++;
			}
			else
			{
				/**
				 * Word-Len = 9 bit. Parity control bit is disabled.
				 * Receive 9-bit data by reading whole 16-bit data in DR
				 * and masking it by 0x1FF
				 */
				*((uint16_t*)pRXBuffer) = pUSARTx->DR & 0x1FF;
				(uint16_t*)pRXBuffer++;
			}
			len--;
		}
		else
		{
			/* Check if parity control bit is enabled */
			if((pUSARTx->CR1 & (1 << USART_CR1_PCE)))
			{
				/**
				 * Word-Len is 8 bit.
				 * Parity control bit is enabled. MSb is replaced by parity bit.
				 * Read 8 bit data and mask MSb with 0x7F;
				 */
				*pRXBuffer = (pUSARTx->DR) & 0x7F;
			}
			else
			{
				/**
				 * Word-Len is 8 bit. Parity control bit is disabled.
				 * Read 8 bit data from DR.
				 */
				*pRXBuffer = (pUSARTx->DR) & 0xFF;
			}
			pRXBuffer++;
			len--;
		}
	}
}


uint8_t USART_TransmitData_IRQ(USART_Handle_t *pUSARTHandler, uint8_t *pTXBuffer, uint32_t len)
{
	uint8_t txState = pUSARTHandler->txState;

	if(txState != USART_STATE_BUSY_IN_TX)
	{
		pUSARTHandler->txState = USART_STATE_BUSY_IN_TX;
		pUSARTHandler->txLen = len;
		pUSARTHandler->pTXBuffer = pTXBuffer;

		/* Enable interrupt for TXE. */
		pUSARTHandler->pUSARTx->CR1 |= (1 << USART_CR1_TXEIE);

		/* Enable interrupt for TC. */
		pUSARTHandler->pUSARTx->CR1 |= (1 << USART_CR1_TCIE);
	}
	return txState;
}

uint8_t USART_ReceiveData_IRQ(USART_Handle_t *pUSARTHandler, uint8_t *pRXBuffer, uint32_t len)
{
	uint8_t rxState = pUSARTHandler->rxState;

	if(rxState != USART_STATE_BUSY_IN_RX)
	{
		pUSARTHandler->rxState = rxState;
		pUSARTHandler->rxLen = len;
		pUSARTHandler->pRXBuffer = pRXBuffer;

		/* Enable interrupt for RXNE. */
		pUSARTHandler->pUSARTx->CR1 |= (1 << USART_CR1_RXNEIE);
	}
	return rxState;
}

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		// Enable Interrupt through ISER registers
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
		// Disable Interrupt through ICER registers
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

void USART_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority)
{
	// Determine IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NUM_PR_BITS);

	*(NVIC_IPR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}

void USART_IRQHandle(USART_Handle_t *pUSARTHandler)
{
	uint32_t temp1 = 0, temp2 = 0, temp3 = 0;

	/* Check for TC flag in Status Register, SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_TC);

	/* Check for TCIE in CR1 to determine if TC interrupt is enabled. */
	temp2 = pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_TCIE);

	if(temp1 && temp2)
	{
		/* Interrupt source is TC, i.e. Transmission complete.
		 * close transmission and call application callback if TxLen is zero
		 */
		if(pUSARTHandler->txState == USART_STATE_BUSY_IN_TX)
		{
			/* Check txLen. If it's zero then close transmission. */
			if(0 == pUSARTHandler->txLen)
			{
				/* Clear TC flag. */
				pUSARTHandler->pUSARTx->SR &= ~(1 << USART_SR_TC);

				/* Disable TCIE and TXEIE to stop generating further interrupts. */
				pUSARTHandler->pUSARTx->CR1 &= ~(1 << USART_CR1_TCIE | USART_CR1_TXEIE);

				pUSARTHandler->pTXBuffer = NULL;
				pUSARTHandler->txState = USART_STATE_IDLE;
				pUSARTHandler->txLen = 0;

				/* Call the application callback function with event USART_EVENT_TX_CMPLT. */
				USART_ApplicationEventCallback(pUSARTHandler, USART_EVENT_TX_CMPLT);
			}
		}
	}

	/* Check for TXE flag in SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_TXE);

	/* Check for TXEIE in CR1 to determine if TXE interrupt is enabled. */
	temp2 = pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_TXEIE);

	if(temp1 && temp2)
	{
		/* Interrupt source is TXE. */
		if(USART_STATE_BUSY_IN_TX == pUSARTHandler->txState)
		{
			/* Keep transmitting data till len = 0. */
			if(pUSARTHandler->txLen > 0)
			{
				/* Check if parity control bit is enabled */
				if(pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_PCE))
				{
					/**
					 * Parity control bit is enabled. MSb is replaced by parity bit.
					 * Transmit 8-bit data by copying to to DR irrespective of WORDLEN = 8-bit or 9-bit.
					 */
					pUSARTHandler->pUSARTx->DR = *((uint8_t *)pUSARTHandler->pTXBuffer);
					pUSARTHandler->pTXBuffer++;
					pUSARTHandler->txLen--;
				}
				else
				{
					/* Parity control bit is disabled */
					/* Check if word length is 9-bit */
					if((pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_M)))
					{
						/* Word length is 9-bit */
						pUSARTHandler->pUSARTx->DR = *((uint16_t *)pUSARTHandler->pTXBuffer) & 0x01FF;
						(uint16_t *)pUSARTHandler->pTXBuffer++;
					}
					else
					{
						/* Word length is 8-bit */
						pUSARTHandler->pUSARTx->DR = *((uint8_t *)pUSARTHandler->pTXBuffer);
						pUSARTHandler->pTXBuffer++;
					}
					pUSARTHandler->txLen--;
				}
			}
		}
	}

	/* Check for RXNE flag in SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_RXNE);

	/* Check for RXNEIE in CR1 to determine if RXNE interrupt is enabled. */
	temp2 = pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_RXNEIE);

	if(temp1 && temp2)
	{
		/* Interrupt source is RXNE. */
		if(USART_STATE_BUSY_IN_RX == pUSARTHandler->rxState)
		{
			/* Keep receiving data till len = 0. */
			if(pUSARTHandler->rxLen > 0)
			{
				/* Check if word length is 9-bit */
				if(pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_M))
				{
					/* Check if parity control bit is enabled */
					if(pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_PCE))
					{
						/**
						 * Word-Len = 9 bit.
						 * Parity control bit is enabled. MSb is replaced by parity bit.
						 * Receive 8-bit data in DR
						 */
						*pUSARTHandler->pRXBuffer = (pUSARTHandler->pUSARTx->DR) & 0xFF;
						pUSARTHandler->pRXBuffer++;
					}
					else
					{
						/**
						 * Word-Len = 9 bit. Parity control bit is disabled.
						 * Receive 9-bit data by reading whole 16-bit data in DR
						 * and masking it by 0x1FF
						 */
						*((uint16_t*)pUSARTHandler->pRXBuffer) = pUSARTHandler->pUSARTx->DR & 0x1FF;
						(uint16_t*)pUSARTHandler->pRXBuffer++;
					}
					pUSARTHandler->rxLen--;
				}
				else
				{
					/* Check if parity control bit is enabled */
					if((pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_PCE)))
					{
						/**
						 * Word-Len is 8 bit.
						 * Parity control bit is enabled. MSb is replaced by parity bit.
						 * Read 8 bit data and mask MSb with 0x7F;
						 */
						*pUSARTHandler->pRXBuffer = (pUSARTHandler->pUSARTx->DR) & 0x7F;
					}
					else
					{
						/**
						 * Word-Len is 8 bit. Parity control bit is disabled.
						 * Read 8 bit data from DR.
						 */
						*pUSARTHandler->pRXBuffer = (pUSARTHandler->pUSARTx->DR) & 0xFF;
					}
					pUSARTHandler->pRXBuffer++;
					pUSARTHandler->rxLen--;
				}
			}
		}

		if(0 == pUSARTHandler->rxLen)
		{
			/* All data has been received. Close the reception. */
			/* RXNE flag is cleared since DR is already read. */

			/* Disable RXENIE to stop generating further interrupts. */
			pUSARTHandler->pUSARTx->CR1 &= ~(1 << USART_CR1_RXNEIE);
			pUSARTHandler->pRXBuffer = NULL;
			pUSARTHandler->rxState = USART_STATE_IDLE;

			/* Call the application callback function with event USART_EVENT_TX_CMPLT. */
			USART_ApplicationEventCallback(pUSARTHandler, USART_EVENT_RX_CMPLT);
		}
	}

	/* Check for CTS flag in SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_CTS);

	/* Check for CTSE in CR3 to determine if CTS is enabled. */
	temp2 = pUSARTHandler->pUSARTx->CR3 & (1 << USART_CR3_CTSE);

	/* Check for CTSIE in CR3 to determine if CTS interrupt is enabled. */
	temp3 = pUSARTHandler->pUSARTx->CR3 & (1 << USART_CR3_CTSE);

	if(temp1 && temp2 && temp3)
	{
		/**
		 * Interrupt source is CTS.
		 * Clear CTS flag by writing 0 to it.
		 */
		pUSARTHandler->pUSARTx->SR &= ~(1 << USART_SR_CTS);

		/* Call the application callback function with event USART_EVENT_CTS. */
		USART_ApplicationEventCallback(pUSARTHandler, USART_EVENT_CTS);
	}

	/* Check for IDLE flag in SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_IDLE);

	/* Check for IDLEIE in CR1 to determine if IDLE interrupt is enabled. */
	temp2 = pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_IDLEIE);

	if(temp1 && temp2)
	{
		/**
		 * Interrupt source is IDLE.
		 * Clear IDLE flag by reading DR since SR is already read.
		 */
		temp1 = pUSARTHandler->pUSARTx->DR;

		/* Call the application callback function with event USART_EVENT_IDLE. */
		USART_ApplicationEventCallback(pUSARTHandler, USART_EVENT_IDLE);
	}

	/* Check for Overrun Detection flag in SR. */
	temp1 = pUSARTHandler->pUSARTx->SR & (1 << USART_SR_ORE);

	/**
	 * Overrun interrupt occurs when either the RXNEIE bit is set
	 * or both the EIE and DMAR bits are set.
	 */
	temp2 = pUSARTHandler->pUSARTx->CR1 & (1 << USART_CR1_RXNEIE);

	if(temp1 && temp2)
	{
		/**
		 * Interrupt source is Overrun Error.
		 * Application will clear the error flag as required.
		 * Call the application callback function with event USART_EVENT_IDLE.
		 */
		USART_ApplicationEventCallback(pUSARTHandler, USART_ERROR_OVERRUN);
	}
}


/*
 * USART Peripheral control APIs
 */
void USART_periCtrl(USART_regDef_t *pUSARTx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pUSARTx->CR1 |= (1 << USART_CR1_UE);
	}
	else
	{
		pUSARTx->CR1 &= ~(1 << USART_CR1_UE);
	}
}

uint8_t USART_GetFlagStatus(USART_regDef_t *pUSARTx, uint32_t statusFlag)
{
	if(pUSARTx->SR & statusFlag)
	{
		return SET;
	}
	return RESET;
}

void USART_ClearFlag(USART_regDef_t *pUSARTx, uint32_t statusFlag)
{
	if((statusFlag == USART_FLAG_CTS) || (statusFlag == USART_FLAG_LBD) || (statusFlag == USART_FLAG_TC) || (statusFlag == USART_FLAG_RXNE))
	{
		pUSARTx->SR &= ~statusFlag;
	}
}

void USART_enableTransmitter(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 |= (1 << USART_CR1_TE);
}

void USART_enableReceiver(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 |= (1 << USART_CR1_RE);
}

void USART_enableTransmitterReceiver(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 |= ((1 << USART_CR1_TE) | (1 << USART_CR1_RE));
}

void USART_disableTransmitter(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 &= ~(1 << USART_CR1_TE);
}

void USART_disableReceiver(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 &= ~(1 << USART_CR1_RE);
}

void USART_disableTransmitterReceiver(USART_regDef_t *pUSARTx)
{
	pUSARTx->CR1 &= ~((1 << USART_CR1_TE) | (1 << USART_CR1_RE));
}

void USART_clearOverrunFlag(USART_regDef_t *pUSARTx)
{
	/**
	 * Clear Overrun Error flag by reading SR followed by DR register.
	 */
	uint32_t temp = 0;
	temp = pUSARTx->SR;
	temp = pUSARTx->DR;

	(void)temp;
}

/*
 * Application callback
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandler, uint8_t AppEvent);


/**********************************************************************
 * Some local Helper function definitions
 */

/**
 * This functions returns the nearest positive integer of a float value
 */
static uint32_t USARTl_round_up(float num)
{
    if((num - (uint32_t)num) > 0.5)
    {
        return (uint32_t)num + 1;
    }
    else
    {
        return (uint32_t)num;
    }
}

/**
 * This function calculates the DIV_FRACTION and DIV_MANTISSA values required for programming Baud Rate Register
 */
static void USARTl_SetBaudRate(USART_regDef_t *pUSARTx, uint32_t baudRate)
{
    uint8_t carry = 0;
    uint8_t fraction = 0;
    uint8_t oversamplingMode = 0;
    uint16_t mantissa = 0;
    uint32_t PCLKx = 0;		//Variable to hold the APB clock
	uint32_t tempreg=0;
    float usart_div = 0.0;

	//Get the value of APB bus clock in to the variable PCLKx
	if(pUSARTx == pUSART1 || pUSARTx == pUSART6)
	{
		//USART1 and USART6 are hanging on APB2 bus
		PCLKx = RCC_GetABP2ClkValue();
	}else
	{
		//USART2 is hanging on APB1 bus
		PCLKx = RCC_GetABP1ClkValue();
	}

	//Check for OVER8 configuration bit
	if(pUSARTx->CR1 & (1 << USART_CR1_OVER8))
	{
		//OVER8 = 1 , over sampling by 8
		oversamplingMode = 8;
	}else
	{
		//OVER8 = 0, over sampling by 16
		oversamplingMode = 16;
	}

	/* Calculate USARTDIV which is a floating value */
	usart_div = (float)(PCLKx/(baudRate * oversamplingMode));

	// Calculate Fraction part
	fraction = (uint8_t)USARTl_round_up((usart_div - (uint32_t)usart_div) * oversamplingMode);

	if(fraction > (oversamplingMode - 1))
	{
	    carry = 1;
	    fraction = 0;
	}

	// Calculate Mantissa part
	mantissa = (uint16_t)(usart_div + carry);

	// Mask Fraction according to oversamplingMode
	if(oversamplingMode == 8)
	{
		fraction &= 0x7;
	}
	else if(oversamplingMode == 16)
	{
		fraction &= 0xF;
	}

	//Place Mantissa and Fraction part in appropriate bit position
	tempreg = ((mantissa << 4) & 0xFFF0) | fraction;

	//Set the value of tempreg to BRR register
	pUSARTx->BRR = tempreg;

/*
    //variables to hold Mantissa and Fraction values
	uint32_t usart_div = 0;
	uint32_t M_part,F_part;

	usartdiv = ((25 * PCLKx) / (2 or 4 *BaudRate));
	//Calculate the Mantissa part
	M_part = usartdiv/100;

	//Place the Mantissa part in appropriate bit position . refer USART_BRR
	tempreg |= M_part << 4;

	//Extract the fraction part
	F_part = (usartdiv - (M_part * 100));

	//Calculate the final fractional
	if(pUSARTx->CR1 & ( 1 << USART_CR1_OVER8))
	 {
	 //OVER8 = 1 , over sampling by 8
	 F_part = ((( F_part * 8)+ 50) / 100)& ((uint8_t)0x07);

	 }else
	 {
	  //over sampling by 16
	  F_part = ((( F_part * 16)+ 50) / 100) & ((uint8_t)0x0F);

	 }

	//Place the fractional part in appropriate bit position . refer USART_BRR
	tempreg |= F_part;

	//copy the value of tempreg in to BRR register
	pUSARTx->BRR = tempreg;
	*/
}
