/*
 * stm32f411xx_spi_driver.h
 *
 *  Created on: Jun 24, 2024
 *      Author: BHARGAV SAIKIA
 */

#ifndef INC_STM32F411XX_SPI_DRIVER_H_
#define INC_STM32F411XX_SPI_DRIVER_H_

#include <stm32f411xx.h>

/*
 * This is a configuration structure for SPIx peripheral
 */

typedef struct
{
	uint8_t SPI_deviceMode;			// Possible device operating modes -> @SPI_DEVICE_MODES
	uint8_t SPI_busConfig;			// Possible bus direction -> @BUS_CONFIG
	uint8_t SPI_clockSpeed;			// Possible clock speeds -> @SPI_CLK_SPEED
	uint8_t SPI_DFF;				// Possible frame formats -> @DATA_FRAME_FORMAT
	uint8_t SPI_CPOL;				// Possible polarity values -> @CPOL
	uint8_t SPI_CPHA;				// Possible phase values -> @CPHA
	uint8_t SPI_SSM;				// Software Slave management options -> @SSM
	uint8_t SPI_SSI;				// Internal Slave Select options -> @SSI
	uint8_t SPI_SSOE;				// Slave Select Output options -> @SSOE
}SPI_Config_t;

/*
 * This is a Handle structure for SPIx peripheral
 */

typedef struct
{
	SPI_regDef_t *pSPIx;				// This holds the base address of the SPI peripheral
	SPI_Config_t SPIConfig;				// This holds the SPI peripheral configuration settings
	uint8_t *pTxBuffer;					// To store the app TX Buffer address
	uint8_t *pRxBuffer;					// To store the app RX Buffer address
	uint32_t TxLen;						// To store the TX length
	uint32_t RxLen;						// To store the RX length
	uint8_t TxState;					// To store the TX state
	uint8_t RxState;					// To store the RX state
}SPI_Handle_t;

/*
 * @SPI_DEVICE_MODES - Device can be in MASTER or SLAVE mode
 */

 #define SPI_DEVICE_MODE_SLAVE		0
 #define SPI_DEVICE_MODE_MASTER		1

/*
 * @BUS_CONFIG - Full Duplex or Half Duplex
 */

 #define SPI_FULL_DUPLEX			1
 #define SPI_HALF_DUPLEX			2
 #define SPI_SIMPLEX_RX_ONLY		3				// For SIMPLEX_TX_ONLY, just MISO needs to be disconnected or kept unconfigured

/*
 * @SPI_CLK_SPEED - Possible SPI Clock speeds
 */
 #define SPI_CLK_SPEED_DIV2			0				// Generates SCK of 8 MHz
 #define SPI_CLK_SPEED_DIV4			1				// Generates SCK of 4 MHz
 #define SPI_CLK_SPEED_DIV8			2				// Generates SCK of 2 MHz
 #define SPI_CLK_SPEED_DIV16		3				// Generates SCK of 1 MHz
 #define SPI_CLK_SPEED_DIV32		4				// Generates SCK of 500 KHz
 #define SPI_CLK_SPEED_DIV64		5				// Generates SCK of 250 KHz
 #define SPI_CLK_SPEED_DIV128		6				// Generates SCK of 125 KHz
 #define SPI_CLK_SPEED_DIV256		7				// Generates SCK of 62.5 KHz

/*
 * @DATA_FRAME_FORMAT - 8bit or 16bit wide data for transmission/reception
 */
 #define SPI_DFF_8BIT				0
 #define SPI_DFF_16BIT				1

 /*
  * @CPOL - Clock polarity
  */
 #define SPI_CPOL_0					0
 #define SPI_CPOL_1					1

 /*
  * @CPHA - Clock phase
  */
 #define SPI_CPHA_0					0
 #define SPI_CPHA_1					1

 /*
  * @SSM - Software Slave Management
  */
 #define SPI_SSM_DI					0
 #define SPI_SSM_EN					1

 /*
  * @SSI - Internal Slave Select
  */
 #define SPI_SSI_DI					0
 #define SPI_SSI_EN					1

 /*
  * @SSI - Internal Slave Select
  */
 #define SPI_SSOE_DI				0
 #define SPI_SSOE_EN				1

 /*
  * Possible SPI Application States
  */
 #define SPI_READY				0
 #define SPI_BUSY_TX			1
 #define SPI_BUSY_RX			2

 /*
  * Possible SPI Application Events
  */
#define SPI_EVENT_TX_CMPLT		1
#define SPI_EVENT_RX_CMPLT		2
#define SPI_EVENT_OVR_ERR		3
#define SPI_EVENT_CRC_ERR		4

 /*
  * Bit position definitions for SPI_CR1
  */
 #define SPI_CR1_CPHA			0
 #define SPI_CR1_CPOL			1
 #define SPI_CR1_MSTR			2
 #define SPI_CR1_BR				3
 #define SPI_CR1_SPE			6
 #define SPI_CR1_LSBFIRST		7
 #define SPI_CR1_SSI			8
 #define SPI_CR1_SSM			9
 #define SPI_CR1_RXONLY			10
 #define SPI_CR1_DFF			11
 #define SPI_CR1_CRCNEXT		12
 #define SPI_CR1_CRCEN			13
 #define SPI_CR1_BIDIOE			14
 #define SPI_CR1_BIDIMODE		15

 /*
  * Bit position definitions for SPI_CR2
  */
 #define SPI_CR2_RXDMAEN		0
 #define SPI_CR2_TXDMAEN		1
 #define SPI_CR2_SSOE			2
 #define SPI_CR2_FRF			4
 #define SPI_CR2_ERRIE			5
 #define SPI_CR2_RXNEIE			6
 #define SPI_CR2_TXEIE			7

 /*
  * Bit position definitions for SPI_SR
  */
 #define SPI_SR_RXNE			0
 #define SPI_SR_TXE				1
 #define SPI_SR_CHSIDE			2
 #define SPI_SR_UDR				3
 #define SPI_SR_CRCERR			4
 #define SPI_SR_MODF			5
 #define SPI_SR_OVR				6
 #define SPI_SR_BSY				7
 #define SPI_SR_FRE				8

 /*
  * SPI status flag definitions
  */
 #define SPI_RXNE_FLAG		(1 << SPI_SR_RXNE)
 #define SPI_TXE_FLAG		(1 << SPI_SR_TXE)
 #define SPI_CRCERR_FLAG	(1 << SPI_SR_CRCERR)
 #define SPI_MODF_FLAG		(1 << SPI_SR_MODF)
 #define SPI_OVR_FLAG		(1 << SPI_SR_OVR)
 #define SPI_BSY_FLAG		(1 << SPI_SR_BSY)
 #define SPI_FRE_FLAG		(1 << SPI_SR_FRE)

 /*
  * @SSI - Internal slave select
  */
 #define SPI_SSI_LOW					0
 #define SPI_SSI_HIGH					1
/*******************************************************************************************************************
 *										APIs supported by this driver
 *					For more information on the APIs, check the function definitions
 *******************************************************************************************************************/

 /*
  * Peripheral clock setup
  */

 void SPI_PCLK_Control(SPI_regDef_t *pSPIx, uint8_t ENorDI);

 /*
  * SPI init and de-init
  */

 void SPI_Init(SPI_Handle_t *pSPIHandle);
 void SPI_DeInit(SPI_regDef_t *pSPIx);

 /*
  * SPI data transmission
  */

  void SPI_sendData(SPI_regDef_t *pSPIx, uint8_t *pTXbuffer, uint32_t len);
  void SPI_receiveData(SPI_regDef_t *pSPIx, uint8_t *pRXbuffer, uint32_t len);

  uint8_t SPI_sendData_IRQ(SPI_Handle_t *pSPIHandle, uint8_t *pTXbuffer, uint32_t len);
  uint8_t SPI_receiveData_IRQ(SPI_Handle_t *pSPIHandle, uint8_t *pRXbuffer, uint32_t len);

 /*
  * SPI IRQ configuration and ISR handling
  */

  void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI);
  void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
  void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

 /*
  * Application Callback
  */
  void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t event);

 /*
  * Miscellaneous APIs
  */
  uint8_t SPI_getFlagStatus(SPI_regDef_t *pSPIx, uint32_t flagName);
  void SPI_PeripheralControl(SPI_regDef_t *pSPIx, uint8_t ENorDI);
  void SPI_clearOVR(SPI_regDef_t *pSPIx);
  void SPI_closeTX(SPI_Handle_t *pSPIHandle);
  void SPI_closeRX(SPI_Handle_t *pSPIHandle);

#endif /* INC_STM32F411XX_SPI_DRIVER_H_ */
