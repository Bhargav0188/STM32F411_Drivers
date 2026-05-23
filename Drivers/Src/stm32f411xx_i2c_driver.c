/*
 * stm32f411xx_i2c_driver.c
 *
 *  Created on: Jan 2, 2025
 *      Author: BHARGAV SAIKIA
 */

#include <stm32f411xx_i2c_driver.h>

/*
 * Some local helper functions
 */

static void I2Cl_generate_Startbit(I2C_regDef_t *pI2Cx);
static void I2Cl_clear_ADDRflag(I2C_Handle_t *pI2CHandle);
static void I2Cl_closeTransmission(I2C_Handle_t *pI2CHandle);
static void I2Cl_closeReception(I2C_Handle_t *pI2CHandle);

/*
 * Peripheral clock setup
 */

void I2C_PCLK_Control(I2C_regDef_t *pI2Cx, uint8_t ENorDI)
{
 	if(ENorDI == ENABLE)
 	{
 		if(pI2Cx == pI2C1)
 		{
 			I2C1_PCLK_EN();
		}
		else if(pI2Cx == pI2C2)
 		{
 			I2C2_PCLK_EN();
		}
		else if(pI2Cx == pI2C3)
 		{
 			I2C3_PCLK_EN();
 		}
	}
	else
	{
		if(pI2Cx == pI2C1)
 		{
 			I2C1_PCLK_DI();
		}
		else if(pI2Cx == pI2C2)
 		{
 			I2C2_PCLK_DI();
		}
		else if(pI2Cx == pI2C3)
 		{
 			I2C3_PCLK_DI();
		}
	}
}

/*
 * I2C init and de-init
 */

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint16_t CCR_regVal = 0;
	uint32_t tempReg = 0;

	// Enable Peripheral Clock
	I2C_PCLK_Control(pI2CHandle->pI2Cx, ENABLE);

	// Program ClkStretch
	tempReg |= (pI2CHandle->I2Cconfig.I2C_ClkStretch << I2C_CR1_NOSTRETCH);

	pI2CHandle->pI2Cx->CR1 = tempReg;
	tempReg = 0;

	// Program I2C_PclkFreq
	tempReg = RCC_GetABP1ClkValue()/1000000;
	pI2CHandle->pI2Cx->CR2 = tempReg;
	tempReg = 0;

	// Program I2C_SlaveAddress
	tempReg |= ((pI2CHandle->I2Cconfig.I2C_SlaveAddress & 0x7F) << 1);
	tempReg |= (1 << 14);				// Reserved bit 14 must be maintained at 1 by software
	pI2CHandle->pI2Cx->OAR1 = tempReg;
	tempReg = 0;

	// Program I2C_SCL speed and duty cycle
	if(pI2CHandle->I2Cconfig.I2C_SCLSpeed <= I2C_SCL_SPEED_SM100K)
	{
		// I2C is configured for Standard Mode
		tempReg &= ~(1 << I2C_CCR_FS);			// Clear F/S bit to 0

		// Program CCR bit fields -> CCR = Freq_APB1/(2*Freq_SCL)
		CCR_regVal = RCC_GetABP1ClkValue()/(2*pI2CHandle->I2Cconfig.I2C_SCLSpeed);
		tempReg |= (CCR_regVal & 0x0FFF) << I2C_CCR_CCR;
	}
	else
	{
		// I2C is configured for Fast Mode
		tempReg |= (1 << I2C_CCR_FS);			// Set F/S bit to 1
		tempReg |= (pI2CHandle->I2Cconfig.I2C_FmModeDuty << I2C_CCR_DUTY);	// Configure Duty Cycle bit

		// Program CCR bit fields
		if(pI2CHandle->I2Cconfig.I2C_FmModeDuty == I2C_FM_DUTY_2)
		{
			// CCR = Freq_APB1/(3*Freq_SCL)
			CCR_regVal = RCC_GetABP1ClkValue()/(3*pI2CHandle->I2Cconfig.I2C_SCLSpeed);
		}
		else
		{
			// CCR = Freq_APB1/(25*Freq_SCL)
			CCR_regVal = RCC_GetABP1ClkValue()/(25*pI2CHandle->I2Cconfig.I2C_SCLSpeed);
		}
		tempReg |= (CCR_regVal & 0x0FFF) << I2C_CCR_CCR;
	}
	pI2CHandle->pI2Cx->CCR = tempReg;
	tempReg = 0;

	// Program t_rise Configuration
	if(pI2CHandle->I2Cconfig.I2C_SCLSpeed <= I2C_SCL_SPEED_SM100K)
	{
		// I2C is configured for Standard Mode -> t_rise = APB1_CLK * 1uS (1uS is derived from I2C specification)
		tempReg = (RCC_GetABP1ClkValue()*0.000001)+1;
	}
	else
	{
		// I2C is configured for Fast Mode
		tempReg = (RCC_GetABP1ClkValue()*0.0000003)+1;
	}
	pI2CHandle->pI2Cx->TRISE = (tempReg & 0x3F);
	tempReg = 0;
}

void I2C_DeInit(I2C_regDef_t *pI2Cx)
{
	if(pI2Cx == pI2C1)
	{
		I2C1_REG_RESET();
	}
	else if(pI2Cx == pI2C2)
	{
		I2C2_REG_RESET();
	}
	else if(pI2Cx == pI2C3)
	{
		I2C3_REG_RESET();
	}
}

/*
 * I2C data transmission
 */

void I2C_Master_sendData(I2C_Handle_t *pI2CHandle, uint8_t *pTXbuffer, uint32_t len, uint8_t SlaveAddr, uint8_t repeatStart)
{
	// Enable I2C peripheral
	I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);

	// Enable ACK if auto ACK is configured
	if(pI2CHandle->I2Cconfig.I2C_AckCtrl == ENABLE)
	{
		I2C_ACKcontrol(pI2CHandle->pI2Cx, ENABLE);
	}

	// Send Start bit
	I2Cl_generate_Startbit(pI2CHandle->pI2Cx);

	// Read SB bit in Status register to confirm that the Start bit transmission is completed
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

	// Transmit Slave Address with R/W bit as 0 by writing to DR
	pI2CHandle->pI2Cx->DR = ((SlaveAddr << 1) & ~(0x1));

	// Read ADDR bit in Status register to confirm that the Address transmission is completed
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

	// Clear ADDR bit
	I2Cl_clear_ADDRflag(pI2CHandle);

	// Transmit data
	while(len)
	{
		// Wait till TXE bit is set
		while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));
		pI2CHandle->pI2Cx->DR = *pTXbuffer;

		pTXbuffer++;
		len--;
	}
	// Wait till TXE and BTF bits are set
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));

	if(repeatStart == I2C_REPEAT_START_DI)
	{
		// Send Stop bit
		I2C_generate_Stopbit(pI2CHandle->pI2Cx);

		// Disable I2C peripheral
		I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);
	}
}

void I2C_Master_receiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRXbuffer, uint32_t len, uint8_t SlaveAddr, uint8_t repeatStart)
{
	// Enable I2C peripheral
	I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);

	// Enable ACK if auto ACK is configured
	if(pI2CHandle->I2Cconfig.I2C_AckCtrl == ENABLE)
	{
		I2C_ACKcontrol(pI2CHandle->pI2Cx, ENABLE);
	}

	// Send Start bit
	I2Cl_generate_Startbit(pI2CHandle->pI2Cx);

	// Read SB bit in Status register to confirm that the Start bit transmission is completed
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

	// Transmit Slave Address with R/W bit as 1 by writing to DR
	pI2CHandle->pI2Cx->DR = ((SlaveAddr << 1) | 1);

	// Read ADDR bit in Status register to confirm that the Address transmission is completed
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

	// If length is one byte
	if(len == 1)
	{
		// Disable ACK before clearing ADDR bit so that NACK is sent after first byte itself
		// This is required here inspite of being already present in I2Cl_clear_ADDRflag,
		// because RxSize of I2C_Handle_t structure is not updated.
		I2C_ACKcontrol(pI2CHandle->pI2Cx, DISABLE);

		// Clear ADDR bit
		I2Cl_clear_ADDRflag(pI2CHandle);

		// Wait till RXNE bit is set
		while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

		if(repeatStart == I2C_REPEAT_START_DI)
		{
			// Send Stop bit
			I2C_generate_Stopbit(pI2CHandle->pI2Cx);

			// Disable I2C peripheral (Not required to make ACK = 1, as it is done in start of API.)
			I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);
		}

		// Read Data
		*pRXbuffer = pI2CHandle->pI2Cx->DR;
	}

	if(len > 1)
	{
		// Clear ADDR bit
		I2Cl_clear_ADDRflag(pI2CHandle);

		// Read data till len = 0
		while(len)
		{
			// Wait till RXNE bit is set
			while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

			if(len == 2)
			{
				/*Clear ACK bit and Send Stop bit -> len = 2 means we are reading the 2nd last byte from DR
													and parallely last byte will be received in shift register.
													So, we must send NACK and stop bit after this */
				I2C_ACKcontrol(pI2CHandle->pI2Cx, DISABLE);

				if(repeatStart == I2C_REPEAT_START_DI)
				{
					// Send Stop bit
					I2C_generate_Stopbit(pI2CHandle->pI2Cx);

					// Disable I2C peripheral (So, not required to make ACK = 1, as it will be done in application)
					I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);
				}

			}
			*pRXbuffer = pI2CHandle->pI2Cx->DR;

			pRXbuffer++;
			len--;
		}
	}
}

void I2C_Slave_sendData(I2C_regDef_t *pI2C, uint8_t data)
{
	/**
	 * Just transmit the data
	 */
	pI2C->DR = data;
}

uint8_t I2C_Slave_receiveData(I2C_regDef_t *pI2C)
{
	/**
	 * Just return the received data
	 */
	return (uint8_t)pI2C->DR;
}

/*********************************************************************
 * @fn      		  - I2C_sendData_IRQ
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -
 */
uint8_t I2C_Master_sendData_IRQ(I2C_Handle_t *pI2CHandle, uint8_t *pTXbuffer, uint32_t len, uint8_t TargetAddr, uint8_t repeatStart)
{
	uint8_t busystate = pI2CHandle->I2C_State;

	if((busystate != I2C_STATE_BUSY_IN_TX) && (busystate != I2C_STATE_BUSY_IN_RX))
	{
		pI2CHandle->pTXBuffer = pTXbuffer;
		pI2CHandle->TxLen = len;
		pI2CHandle->I2C_State = I2C_STATE_BUSY_IN_TX;
		pI2CHandle->Target_Address = TargetAddr;
		pI2CHandle->repeatStart = repeatStart;

		// Enable I2C peripheral
		I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);

		// Enable ACK if auto ACK is configured
		if(pI2CHandle->I2Cconfig.I2C_AckCtrl == ENABLE)
		{
			I2C_ACKcontrol(pI2CHandle->pI2Cx, ENABLE);
		}

		//Implement code to Generate START Condition
		I2Cl_generate_Startbit(pI2CHandle->pI2Cx);

		//Implement the code to enable Buffer Interrupt through ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable Event Interrupt through ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable Error Interrupt through ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}

/*********************************************************************
 * @fn      		  - I2C_receiveData_IRQ
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -
 */
uint8_t I2C_Master_receiveData_IRQ(I2C_Handle_t *pI2CHandle, uint8_t *pRXbuffer, uint32_t len, uint8_t TargetAddr, uint8_t repeatStart)
{
	uint8_t busystate = pI2CHandle->I2C_State;

	if((busystate != I2C_STATE_BUSY_IN_TX) && (busystate != I2C_STATE_BUSY_IN_RX))
	{
		pI2CHandle->pRXBuffer = pRXbuffer;
		pI2CHandle->RxLen = len;
		pI2CHandle->I2C_State = I2C_STATE_BUSY_IN_RX;
		pI2CHandle->RxSize = len;							//Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->Target_Address = TargetAddr;
		pI2CHandle->repeatStart = repeatStart;

		// Enable I2C peripheral
		I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);

		// Enable ACK if auto ACK is configured
		if(pI2CHandle->I2Cconfig.I2C_AckCtrl == ENABLE)
		{
			I2C_ACKcontrol(pI2CHandle->pI2Cx, ENABLE);
		}

		//Implement code to Generate START Condition
		I2Cl_generate_Startbit(pI2CHandle->pI2Cx);

		//Implement the code to enable Buffer Interrupt through ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable Event Interrupt through ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable Error Interrupt through ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}

/*
 * I2C IRQ configuration and ISR handling
 */

void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI)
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

void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// Determine IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NUM_PR_BITS);

	*(NVIC_IPR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	/**
	 * Interrupt handling for both Master and Slave mode of a device
	 */

	uint32_t temp1, temp2, temp3;

	temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN); 	// Check if Event Interrupt is enabled
	temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);	// Check if Buffer Interrupt is enabled for TX/RX

	/* Handle interrupt generated by Start event
	 * Note: SB flag is only applicable in Master Mode
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);
	if(temp1 && temp3)
	{
		/*
		 * SB flag is set
		 * Determine if I2C bus was in TX state or RX state
		 */
		if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_TX)
		{
			// Transmit Slave Address with R/W bit as 0 by writing to DR
			pI2CHandle->pI2Cx->DR = ((pI2CHandle->Target_Address << 1) & ~(0x1));
		}
		else if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_RX)
		{
			// Transmit Slave Address with R/W bit as 1 by writing to DR
			pI2CHandle->pI2Cx->DR = ((pI2CHandle->Target_Address << 1) | 1);
		}
	}

	/* Handle interrupt generated by ADDR event
	 * Note: Master Mode : Address is sent and ACK received
	 * 		 Slave Mode	 : Address matched with Own address
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);
	if(temp1 && temp3)
	{
		//ADDR flag is set
		I2Cl_clear_ADDRflag(pI2CHandle);
	}

	/**
	 *  Handle interrupt generated by BTF event (Byte Transfer Finished)
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);
	if(temp1 && temp3)
	{
		/*
		 * BTF flag is set
		 * This can indicate that all bytes are transmitted. In received mode, it indicates overrun condition
		 * Determine if I2C bus was in TX state or RX state
		 */
		if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_TX)
		{
			// Ensure TXE bit is still set
			if(I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE))
			{
				/*
				 * BTF, TXE = 1 -> Close I2C Transaction
				 */
				if(pI2CHandle->TxLen == 0)
				{
					// Send STOP bit if no repeatStart
					if(pI2CHandle->repeatStart == I2C_REPEAT_START_DI)
					{
						I2C_generate_Stopbit(pI2CHandle->pI2Cx);
					}

					// Reset all member elements of I2C handle structure
					I2Cl_closeTransmission(pI2CHandle);

					// Notify the application about transmission complete
					I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_TX_CMPLT);
				}
			}
		}

		/*
		 * Do nothing if I2C is in receive state. If BTF is set, then it means overrun condition.
		 * Both Shift Register (SR) and RXNE bit are set, and data is waiting to be read, which will
		 * be handled by the RXNE event handler.
		 */
	}

	/*
	 * Handle interrupt generated by STOP event. Applicable only in Target Mode.
	 * This flag will never be set in Controller mode, since controller sets/resets the STOP bit.
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_STOPF);
	if(temp1 && temp3)
	{
		// STOPF flag is set. Clear it by reading SR1(already done in temp3) and then write CR1
		pI2CHandle->pI2Cx->CR1 |= 0x0000; // Writing to CR1, but cannot change any bits so OR with 0x0000.

		// Notify application that STOP is detected
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_STOP);
	}

	/*
	 * Handle interrupt generated by TXE event.
	 * Means, Data Register (DR) is empty. Handle it by sending data if Length is not 0.
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);
	if(temp1 && temp2 && temp3)
	{
		// Check if device is in Controller Mode
		if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
		{
			//TXE flag is set. Start transmitting data if I2C_STATE is in TX
			if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_TX)
			{
				if(pI2CHandle->TxLen > 0)
				{
					// Load data into DR
					pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTXBuffer);

					// Decrement TxLen
					pI2CHandle->TxLen--;

					//Increment Buffer address
					pI2CHandle->pTXBuffer++;
				}
			}
		}
		else
		{
			/**
			 * Device is in Target Mode. Data is being requested by Controller.
			 * Determine if Target is in Transmitter mode by checking TRA bit of SR2 register.
			 * TRA bit status is determined by the Read/nWrite bit during device addressing
			 */
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_SEND_DATA);
			}
		}
	}

	/*
	 * Handle interrupt generated by RXNE event.
	 * Means, Data Register (DR) is not empty. Handle it by reading data.
	 */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);
	if(temp1 && temp2 && temp3)
	{
		// Check if device is in Master Mode
		if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
		{
			if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_RX)
			{
				// Read data
				if(pI2CHandle->RxSize == 1)
				{
					*pI2CHandle->pRXBuffer = pI2CHandle->pI2Cx->DR;
					pI2CHandle->RxLen--;
					// Since only one byte is received, need not increment pRXBuffer pointer.
				}

				if(pI2CHandle->RxSize > 1)
				{
					if(pI2CHandle->RxLen == 2)
					{
						// Clear the ACK bit to send NACK after the last byte received.
						I2C_ACKcontrol(pI2CHandle->pI2Cx, DISABLE);
					}
					*pI2CHandle->pRXBuffer = pI2CHandle->pI2Cx->DR;
					pI2CHandle->pRXBuffer++;
					pI2CHandle->RxLen--;
				}

				/*
				 * Close the transaction is length reached 0.
				 * In TXE event, this is not required since closing the transaction is handled by the BTF event.
				 */
				if(pI2CHandle->RxLen == 0)
				{
					// Send STOP bit if no repeatStart
					if(pI2CHandle->repeatStart == I2C_REPEAT_START_DI)
					{
						I2C_generate_Stopbit(pI2CHandle->pI2Cx);
					}

					// Reset all member elements of I2C handle structure
					I2Cl_closeReception(pI2CHandle);

					// Notify the application about transmission complete
					I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_RX_CMPLT);
				}
			}
		}
		else
		{
			/**
			 * Device is in Target Mode. Data is being sent by Controller.
			 * Determine if Target is in Receiver mode by checking TRA bit of SR2 register.
			 * TRA bit status is determined by the Read/nWrite bit during device addressing
			 */
			if(!(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EVENT_RCV_DATA);
			}
		}
	}
}

/*********************************************************************
 * @fn      		  - I2C_ER_IRQHandling
 *
 * @brief             - This function handles various error events during I2C transaction
 * 						and notifies the application
 *
 * @param[in]         - pI2CHandle -> Pointer to the I2C handle structure
 *
 * @return            - Void
 *
 * @Note              - None
 */
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp1 = 0, temp2 = 0;

    //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);

	/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2)
	{
		//This is Bus error

		//Clear the bus error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);

		//Notify application about Bus error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}

	/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Clear the arbitration lost error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);

		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
	}

	/***********************Check for ACK failure  error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

	    //Clear the ACK failure error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);

		//Notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
	}

	/***********************Check for Overrun/underrun error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/Underrun

	    //Clear the Overrun/Underrun error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);

		//Notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
	}

	/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & (1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

	    //Clear the Time out error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);

		//Notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
	}
}

/*
 * Miscellaneous APIs
 */
uint8_t I2C_getFlagStatus(I2C_regDef_t *pI2Cx, uint32_t flagName)
{
	if(pI2Cx->SR1 & flagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void I2C_PeripheralControl(I2C_regDef_t *pI2Cx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}

void I2C_Reset(I2C_regDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_SWRST);
	pI2Cx->CR1 &= ~(1 << I2C_CR1_SWRST);
}

void I2C_ACKcontrol(I2C_regDef_t *pI2Cx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}

void I2C_generate_Stopbit(I2C_regDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

void I2C_TargetEnableDisableCallbackEvents(I2C_regDef_t *pI2Cx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
	}
	else
	{
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITERREN);
	}
}

/*
 * Local Helper functions
 */

static void I2Cl_generate_Startbit(I2C_regDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}


static void I2Cl_clear_ADDRflag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummyRead = 0;

	/*
	 * Process of clearing ADDR is different for Controller Receive Mode, and when length is 1.
	 * Need to disable ACK first (for sending NACK after first byte itself) and then clear ADDR.
	 * In other modes such as Controller TX/RX(length > 1) and Target TX/RX mode, the process is same.
	 */

	/*
	 * Check if device is Controller or Target mode
	 */
	if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
	{
		// Device is in Controller mode.
		if(pI2CHandle->I2C_State == I2C_STATE_BUSY_IN_RX)
		{
			if(pI2CHandle->RxSize == 1)
			{
				// Disable ACK before clearing ADDR bit so that NACK is sent after first byte itself
				I2C_ACKcontrol(pI2CHandle->pI2Cx, DISABLE);

				// Clear the ADDR flag (read SR1, SR2)
				dummyRead = pI2CHandle->pI2Cx->SR1;
				dummyRead = pI2CHandle->pI2Cx->SR2;
				(void)dummyRead;
			}
			// Write for Controller RX mode when length is >= 2.
			else
			{
				/* Clear the ADDR flag (read SR1, SR2) */
				dummyRead = pI2CHandle->pI2Cx->SR1;
				dummyRead = pI2CHandle->pI2Cx->SR2;
				(void)dummyRead;
			}
		}
		else
		{
			/* Clear the ADDR flag (read SR1, SR2) */
			dummyRead = pI2CHandle->pI2Cx->SR1;
			dummyRead = pI2CHandle->pI2Cx->SR2;
			(void)dummyRead;
		}
	}
	else
	{
		/* Device is in Target mode. Clear the ADDR flag (read SR1, SR2)*/
		dummyRead = pI2CHandle->pI2Cx->SR1;
		dummyRead = pI2CHandle->pI2Cx->SR2;
		(void)dummyRead;
	}
}

static void I2Cl_closeTransmission(I2C_Handle_t *pI2CHandle)
{
	// Disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	// Disable ITEVTEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->I2C_State = I2C_STATE_READY;
	pI2CHandle->pTXBuffer = NULL;
	pI2CHandle->TxLen = 0;
	pI2CHandle->Target_Address = 0;
	pI2CHandle->repeatStart = I2C_REPEAT_START_DI;

	// Disable I2C peripheral (Not required to make ACK = 1, as it is done in start of API.)
	I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);
}

static void I2Cl_closeReception(I2C_Handle_t *pI2CHandle)
{
	// Disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	// Disable ITEVTEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->I2C_State = I2C_STATE_READY;
	pI2CHandle->pRXBuffer = NULL;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;
	pI2CHandle->Target_Address = 0;
	pI2CHandle->repeatStart = I2C_REPEAT_START_DI;

	// Disable I2C peripheral (Not required to make ACK = 1, as it is done in start of API.)
	I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);
}

/*
 * Application Callback
 */
__weak void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t event)
{
	/**
	 * This is a weak implementation and will be overridden by application defined function
	 */
}
