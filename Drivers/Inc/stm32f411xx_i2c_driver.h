/*
 * stm32f411xx_i2c_driver.h
 *
 *  Created on: Jan 2, 2025
 *      Author: BHARGAV SAIKIA
 */

#ifndef INC_STM32F411XX_I2C_DRIVER_H_
#define INC_STM32F411XX_I2C_DRIVER_H_

#include <stm32f411xx.h>

/*
 * Define the configuration structure for initializing the I2C peripheral
 * Configurable parameters
	  * 1. Configure own address
	  * 2. Clock Stretch enable
	  * 3. General call enable
	  * 4. PEC enable
	  * 5. ARP enable
	  * 6. Configure SMBus type
	  * 7. Configure SMBus mode
	  * 8. DMA enable
	  * 9. Buffer Interrupt Enable
	  * 10. Event Interrupt Enable
	  * 11. Error Interrupt Enable
	  * 12. Peripheral Clock Frequency
	  * 13. Configure rise time
	  * 14. Analog filter enable
	  * 15. Configure Digital filter
 */
typedef struct
{
	uint8_t I2C_AckCtrl;			// ENABLE or DISABLE auto ACK
	uint8_t I2C_ClkStretch;			// I2C Clock Stretch options -> @ClkStretch
	uint8_t I2C_FmModeDuty;			// Possible I2C Duty Cycle values in FM -> @FM_DutyCycle
	uint8_t I2C_SlaveAddress;		// Any user-defined 7-bit address (10-bit address not supported)
	uint32_t I2C_SCLSpeed;			// Possible I2C SCL speed modes -> @SCLSpeed
	uint8_t I2C_IntBuffer;
	uint8_t I2C_IntEvent;
	uint8_t I2C_IntError;
}I2C_Config_t;

/*
 * Define the I2C handler
 */
typedef struct
{
	I2C_regDef_t *pI2Cx;
	I2C_Config_t I2Cconfig;
	uint8_t *pTXBuffer;
	uint8_t *pRXBuffer;
	uint8_t I2C_State;
	uint8_t Target_Address;
	uint8_t repeatStart;
	uint32_t TxLen;
	uint32_t RxLen;
	uint32_t RxSize;
}I2C_Handle_t;


/*
 * @ClkStretch
 */
#define I2C_CLK_STRETCH_EN	0
#define I2C_CLK_STRETCH_DI	1
#define I2C_REPEAT_START_EN	1
#define I2C_REPEAT_START_DI	0

/*
 * @SCLSpeed
 */
#define I2C_SCL_SPEED_SM25K		25000U
#define I2C_SCL_SPEED_SM50K		50000U
#define I2C_SCL_SPEED_SM100K	100000U
#define I2C_SCL_SPEED_FM200K	200000U
#define I2C_SCL_SPEED_FM400K	400000U

/*
 * @FM_DutyCycle
 */
#define I2C_FM_DUTY_2		0
#define I2C_FM_DUTY_16_9	1

/*
 * I2C Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE			0
#define I2C_CR1_NOSTRETCH	7
#define I2C_CR1_START		8
#define I2C_CR1_STOP		9
#define I2C_CR1_ACK			10
#define I2C_CR1_SWRST		15

/*
 * I2C Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ		0
#define I2C_CR2_ITERREN		8
#define I2C_CR2_ITEVTEN		9
#define I2C_CR2_ITBUFEN		10

/*
 * I2C Bit position definitions I2C_SR1
 */
#define I2C_SR1_SB			0
#define I2C_SR1_ADDR		1
#define I2C_SR1_BTF			2
#define I2C_SR1_ADD10		3
#define I2C_SR1_STOPF		4
#define I2C_SR1_RXNE		6
#define I2C_SR1_TXE			7
#define I2C_SR1_BERR		8
#define I2C_SR1_ARLO		9
#define I2C_SR1_AF			10
#define I2C_SR1_OVR			11
#define I2C_SR1_TIMEOUT		14

/*
 * I2C Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL			0
#define I2C_SR2_BUSY		1
#define I2C_SR2_TRA			2
#define I2C_SR2_GENCALL		4
#define I2C_SR2_DUALF		7

/*
 * I2C Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR			0
#define I2C_CCR_DUTY		14
#define I2C_CCR_FS			15

/*
 * I2C status flag definitions
 */
#define I2C_FLAG_SB			(1 << I2C_SR1_SB)
#define I2C_FLAG_ADDR		(1 << I2C_SR1_ADDR)
#define I2C_FLAG_BTF		(1 << I2C_SR1_BTF)
#define I2C_FLAG_ADD10		(1 << I2C_SR1_ADD10)
#define I2C_FLAG_STOP		(1 << I2C_SR1_STOPF)
#define I2C_FLAG_RXNE		(1 << I2C_SR1_RXNE)
#define I2C_FLAG_TXE		(1 << I2C_SR1_TXE)
#define I2C_FLAG_BERR		(1 << I2C_SR1_BERR)
#define I2C_FLAG_ARLO		(1 << I2C_SR1_ARLO)
#define I2C_FLAG_AF			(1 << I2C_SR1_AF)
#define I2C_FLAG_OVR		(1 << I2C_SR1_OVR)
#define I2C_FLAG_TIMEOUT	(1 << I2C_SR1_TIMEOUT)

/*
 * I2C application states
 */
#define I2C_STATE_READY			0
#define I2C_STATE_BUSY_IN_TX	1
#define I2C_STATE_BUSY_IN_RX	2

/*
 * I2C application and error events
 */
#define I2C_EVENT_TX_CMPLT		0
#define I2C_EVENT_RX_CMPLT		1
#define I2C_EVENT_STOP			2
#define I2C_EVENT_SEND_DATA		3
#define I2C_EVENT_RCV_DATA		4
#define I2C_ERROR_BERR			5
#define I2C_ERROR_ARLO			6
#define I2C_ERROR_AF			7
#define I2C_ERROR_OVR   		8
#define I2C_ERROR_TIMEOUT		9

/*******************************************************************************************************************
 *										APIs supported by this driver
 *					For more information on the APIs, check the function definitions
 *******************************************************************************************************************/

/*
 * Peripheral clock setup
 */

void I2C_PCLK_Control(I2C_regDef_t *pI2Cx, uint8_t ENorDI);

/*
 * I2C init and de-init
 */

void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_regDef_t *pI2Cx);

/*
 * I2C data transmission
 */

void I2C_Master_sendData(I2C_Handle_t *pI2CHandle, uint8_t *pTXbuffer, uint32_t len, uint8_t SlaveAddr, uint8_t repeatStart);
void I2C_Master_receiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRXbuffer, uint32_t len, uint8_t SlaveAddr, uint8_t repeatStart);
void I2C_Slave_sendData(I2C_regDef_t *pI2C, uint8_t data);
uint8_t I2C_Slave_receiveData(I2C_regDef_t *pI2C);

uint8_t I2C_Master_sendData_IRQ(I2C_Handle_t *pI2CHandle, uint8_t *pTXbuffer, uint32_t len, uint8_t TargetAddr, uint8_t repeatStart);
uint8_t I2C_Master_receiveData_IRQ(I2C_Handle_t *pI2CHandle, uint8_t *pRXbuffer, uint32_t len, uint8_t TargetAddr, uint8_t repeatStart);

/*
 * I2C IRQ configuration and ISR handling
 */

void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI);
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);

/*
 * Miscellaneous APIs
 */
uint8_t I2C_getFlagStatus(I2C_regDef_t *pI2Cx, uint32_t flagName);
void I2C_PeripheralControl(I2C_regDef_t *pI2Cx, uint8_t ENorDI);
void I2C_Reset(I2C_regDef_t *pI2Cx);
void I2C_ACKcontrol(I2C_regDef_t *pI2Cx, uint8_t ENorDI);
void I2C_generate_Stopbit(I2C_regDef_t *pI2Cx);
void I2C_TargetEnableDisableCallbackEvents(I2C_regDef_t *pI2Cx, uint8_t ENorDI);

/*
 * Application Callback
 */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t event);


#endif /* INC_STM32F411XX_I2C_DRIVER_H_ */
