/*
 * stm32f411xx_usart_driver.h
 *
 *  Created on: Jan 4, 2025
 *      Author: BHARGAV SAIKIA
 */

#ifndef INC_STM32F411XX_USART_DRIVER_H_
#define INC_STM32F411XX_USART_DRIVER_H_

#include <stm32f411xx.h>

/*
 * Define the configuration structure for initializing the USART peripheral
 */
typedef struct
{
	/*
	 * Configurable parameters
	 * 1. Device Mode (TX only, RX only, Both TX and RX
	 * 1. Baudrate
	 * 2. Oversampling mode
	 * 3. Parity enable and Parity selection
	 * 4. Word length
	 * 5. Wakeup Method
	 * 6. USART enable and disable will be done by separate APIs
	 * 7. Interrupt Configurations will be done later
	 * 8. TE, RE, RWU, SBK will be given APIs
	 * 9. LIN mode enable
	 * 10. Configure Stop bits
	 * 11. Synchronous mode enable (Clock enable)
	 * 12. Configure CPOL, CPHA
	 * 13. Last Bit Clock pulse output enable
	 * 14. Configure Lin break detection length
	 * 15. Configure Address of the USART node
	 */
	uint8_t USART_deviceMode;		// Possible device modes -> @USART_DEVICE_MODES
	uint8_t USART_baudRate;			// Possible BaudRates -> @USART_BAUDRATES
	uint8_t USART_stopBits;			// Possible number of stop bits -> @USART_NUM_STOPBITS
	uint8_t USART_wordLen;			// Possible word length values -> @USART_WORDLENGTH
	uint8_t USART_parityCtrl;		// Parity Control options -> @USART_PARITY_CTRL
	uint8_t USART_HWflowCtrl;		// Hardware Flow Control opions -> @USART_HW_FLOW_CTRL
}USART_Config_t;

/*
 * Define the USART handler
 */
typedef struct
{
	USART_regDef_t *pUSARTx;
	USART_Config_t USART_Config;
	uint8_t* pTXBuffer;
	uint8_t* pRXBuffer;
	uint8_t txState;
	uint8_t rxState;
	uint8_t txLen;
	uint8_t rxLen;
}USART_Handle_t;

/*
 * Possible Oversampling Modes
 */
#define USART_OVER_16		0
#define USART_OVER_8		1

/*
 * @USART_DEVICE_MODES
 */
#define USART_MODE_TX_ONLY		0
#define	USART_MODE_RX_ONLY		1
#define	USART_MODE_TX_RX		2

/*
 * @USART_BAUDRATES
 */
#define USART_BAUD_1200			1200
#define	USART_BAUD_2400			2400
#define	USART_BAUD_9600			9600
#define	USART_BAUD_19200		19200
#define	USART_BAUD_38400		38400
#define	USART_BAUD_57600		57600
#define	USART_BAUD_115200		115200
#define	USART_BAUD_230400		230400
#define	USART_BAUD_460800		460800
#define USART_BAUD_896000		896000
#define	USART_BAUD_921600		921600
#define	USART_BAUD_1792_KBPS	1792000
#define	USART_BAUD_1843_KBPS	1843200
#define	USART_BAUD_2_MBPS		2000000
#define USART_BAUD_3_MBPS		3000000
#define	USART_BAUD_3584_KBPS	3584000
#define	USART_BAUD_3686_KBPS	3686400
#define USART_BAUD_7168_KBPS	7168000
#define USART_BAUD_7373_KBPS	7372800
#define USART_BAUD_9_MBPS		9000000
#define USART_BAUD_10P5_MBPS	10500000

/*
 * @USART_NUM_STOPBITS
 */
#define USART_STOPBITS_1		0
#define USART_STOPBITS_0P5		1
#define USART_STOPBITS_2		2
#define USART_STOPBITS_1P5		3

/*
 * @USART_WORDLENGTH
 */
#define USART_WORDLEN_8_BITS	0
#define USART_WORDLEN_9_BITS	1

/*
 * @USART_PARITY_CTRL
 */
#define USART_PARITY_EVEN		0
#define USART_PARITY_ODD		1
#define USART_PARITY_DISABLE	2

/*
 * @USART_HW_FLOW_CTRL
 */
#define USART_HW_FLOW_CTRL_NONE			0
#define USART_HW_FLOW_CTRL_CTS			1
#define USART_HW_FLOW_CTRL_RTS			2
#define USART_HW_FLOW_CTRL_CTS_RTS		3

/******************************************************************************
 * USART register bit definitions
 ******************************************************************************/
/*
 * Bit position definitions for USART_SR
 */
#define USART_SR_PE		0		// Parity Error
#define USART_SR_FE		1		// Framing Error
#define USART_SR_NF		2		// Noise detected flag
#define USART_SR_ORE	3		// Overrun Error
#define USART_SR_IDLE	4		// IDLE line detected
#define USART_SR_RXNE	5		// Read data register not empty
#define USART_SR_TC		6		// Transmission complete
#define USART_SR_TXE	7		// Transmit data register empty
#define USART_SR_LBD	8		// LIN break detection flag
#define USART_SR_CTS	9		// CTS flag

/*
 * Bit position definitions for USART_CR1
 */
#define USART_CR1_SBK		0		// Send break
#define USART_CR1_RWU		1		// Receiver wakeup
#define USART_CR1_RE		2		// Receiver enable
#define USART_CR1_TE		3		// Transmitter enable
#define USART_CR1_IDLEIE	4		// IDLE interrupt enable
#define USART_CR1_RXNEIE	5		// RXNE interrupt enable
#define USART_CR1_TCIE		6		// Transmission complete interrupt enable
#define USART_CR1_TXEIE		7		// TXE interrupt enable
#define USART_CR1_PEIE		8		// PE interrupt enable
#define USART_CR1_PS		9		// Parity selection
#define USART_CR1_PCE		10		// Parity control enable
#define USART_CR1_WAKE		11		// Wakeup method
#define USART_CR1_M			12		// Word length
#define USART_CR1_UE		13		// USART enable
#define USART_CR1_OVER8		15		// Oversampling mode

/*
 * Bit position definitions for USART_CR2
 */
#define USART_CR2_LBDL		5		// Send break
#define USART_CR2_LBDIE		6		// Receiver wakeup
#define USART_CR2_LBCL		8		// Receiver enable
#define USART_CR2_CPHA		9		// Transmitter enable
#define USART_CR2_CPOL		10		// IDLE interrupt enable
#define USART_CR2_CLKEN		11		// RXNE interrupt enable
#define USART_CR2_STOP		12		// Transmission complete interrupt enable
#define USART_CR2_LINEN		14		// TXE interrupt enable

/*
 * Bit position definitions for USART_CR3
 */
#define USART_CR3_EIE		0		// Error interrupt enable
#define USART_CR3_IREN		1		// IrDA mode enable
#define USART_CR3_IRLP		2		// IrDA low-power
#define USART_CR3_HDSEL		3		// Half-duplex selection
#define USART_CR3_NACK		4		// Smartcard NACK enable
#define USART_CR3_SCEN		5		// Smartcard mode enable
#define USART_CR3_DMAR		6		// DMA enable receiver
#define USART_CR3_DMAT		7		// DMA enable transmitter
#define USART_CR3_RTSE		8		// RTS enable
#define USART_CR3_CTSE		9		// CTS enable
#define USART_CR3_CTSIE		10		// CTS interrupt enable
#define USART_CR3_ONEBIT	11		// One sample bit method enable

/******************************************************************************
 * USART status flag definitions
 ******************************************************************************/
#define USART_FLAG_PE		(1 << USART_SR_PE)
#define USART_FLAG_FE		(1 << USART_SR_FE)
#define USART_FLAG_NF		(1 << USART_SR_NF)
#define USART_FLAG_ORE		(1 << USART_SR_ORE)
#define USART_FLAG_IDLE		(1 << USART_SR_IDLE)
#define USART_FLAG_RXNE		(1 << USART_SR_RXNE)
#define USART_FLAG_TC		(1 << USART_SR_TC)
#define USART_FLAG_TXE		(1 << USART_SR_TXE)
#define USART_FLAG_LBD		(1 << USART_SR_LBD)
#define USART_FLAG_CTS		(1 << USART_SR_CTS)

/******************************************************************************
 * USART application states
 ******************************************************************************/
#define USART_STATE_IDLE		0
#define USART_STATE_BUSY_IN_TX	1
#define USART_STATE_BUSY_IN_RX	2

/******************************************************************************
 * USART application and error events
 ******************************************************************************/
#define USART_EVENT_TX_CMPLT	0
#define USART_EVENT_RX_CMPLT	1
#define USART_EVENT_CTS			2
#define USART_EVENT_IDLE		3
#define USART_ERROR_OVERRUN		4

/******************************************************************************
 * USART driver APIs
 ******************************************************************************/
/*
 * Peripheral Clock control (Enable or Disable)
 */
void USART_PCLK_Control(USART_regDef_t *pUSARTx, uint8_t ENorDI);

/*
 * USART Init and DeInit
 */
void USART_Init(USART_Handle_t *pUSARTHandler);
void USART_DeInit(USART_regDef_t *pUSARTx);

/*
 * Data Transmit and Receive APIs
 */
void USART_TransmitData(USART_regDef_t *pUSARTx, uint8_t *pTXBuffer, uint32_t len);
void USART_ReceiveData(USART_regDef_t *pUSARTx, uint8_t *pRXBuffer, uint32_t len);
uint8_t USART_TransmitData_IRQ(USART_Handle_t *pUSARTHandler, uint8_t *pTXBuffer, uint32_t len);
uint8_t USART_ReceiveData_IRQ(USART_Handle_t *pUSARTHandler, uint8_t *pRXBuffer, uint32_t len);

/*
 * USART Peripheral control APIs
 */
void USART_periCtrl(USART_regDef_t *pUSARTx, uint8_t ENorDI);
uint8_t USART_GetFlagStatus(USART_regDef_t *pUSARTx, uint32_t statusFlag);
void USART_ClearFlag(USART_regDef_t *pUSARTx, uint32_t statusFlag);
void USART_enableTransmitter(USART_regDef_t *pUSARTx);
void USART_enableReceiver(USART_regDef_t *pUSARTx);
void USART_enableTransmitterReceiver(USART_regDef_t *pUSARTx);
void USART_disableTransmitter(USART_regDef_t *pUSARTx);
void USART_disableReceiver(USART_regDef_t *pUSARTx);
void USART_disableTransmitterReceiver(USART_regDef_t *pUSARTx);
void USART_clearOverrunFlag(USART_regDef_t *pUSARTx);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void USART_IRQHandle(USART_Handle_t *pUSARTHandler);

/*
 * Application callback
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t AppEvent);

#endif /* INC_STM32F411XX_USART_DRIVER_H_ */
