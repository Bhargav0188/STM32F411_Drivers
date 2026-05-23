/*
 * stm32f411xx.h
 *
 *  Created on: Jun 13, 2024
 *      Author: BHARGAV SAIKIA
 *
 * This driver has APIs only for a few peripherals.
 * Peripherals are GPIO, I2C, SPI, UART.
 * Drivers for other peripherals can be written as and when required.
 */

#ifndef INC_STM32F411XX_H_
#define INC_STM32F411XX_H_

#include <stdint.h>
#include <stddef.h>

#define __weak __attribute__((weak))

/************************************** Processor Specific Details ***********************************************************/
/*
 * ARM CORTEX-M4 processor NVIC ISERx register Addresses
 */
#define NVIC_ISER0				((volatile uint32_t *)0xE000E100)
#define NVIC_ISER1				((volatile uint32_t *)0xE000E104)
#define NVIC_ISER2				((volatile uint32_t *)0xE000E108)
#define NVIC_ISER3				((volatile uint32_t *)0xE000E10C)
#define NVIC_ISER4				((volatile uint32_t *)0xE000E110)
#define NVIC_ISER5				((volatile uint32_t *)0xE000E114)
#define NVIC_ISER6				((volatile uint32_t *)0xE000E118)
#define NVIC_ISER7				((volatile uint32_t *)0xE000E11C)

/*
 * ARM CORTEX-M4 processor NVIC ICERx register Addresses
 */
#define NVIC_ICER0				((volatile uint32_t *)0xE000E180)
#define NVIC_ICER1				((volatile uint32_t *)0xE000E184)
#define NVIC_ICER2				((volatile uint32_t *)0xE000E188)
#define NVIC_ICER3				((volatile uint32_t *)0xE000E18C)
#define NVIC_ICER4				((volatile uint32_t *)0xE000E190)
#define NVIC_ICER5				((volatile uint32_t *)0xE000E194)
#define NVIC_ICER6				((volatile uint32_t *)0xE000E198)
#define NVIC_ICER7				((volatile uint32_t *)0xE000E19C)

/*
 * ARM CORTEX-M4 processor Priority Register Base Address
 */
#define NVIC_IPR_BASE_ADDR		((volatile uint32_t *)0xE000E400)

/*
 * Number of priority bits implemented in STM32f411xx
 */
#define NUM_PR_BITS				4


/************************************** MCU Specific Details ***********************************************************/
/*
 * Base Addresses of Flash and SRAM memories
 */

#define DRV_FLASH_BASEADDR		0x08000000U				// Base address for Main Memory/Flash Memory
#define DRV_SRAM1_BASEADDR		0x20000000U				// Base address for SRAM Memory
#define DRV_ROM_BASEADDR		0x1FFF0000U				// Base address for ROM/System Memory
#define DRV_OTP_BASEADDR		0x1FFF7800U				// Base address for OTP Memory

/*
 * Base Addresses of all Peripheral bus
 */

#define DRV_PERIPH_BASEADDR		0x40000000U				// Base address for all peripherals
#define DRV_APB1_BASEADDR		DRV_PERIPH_BASEADDR		// Base address for APB1 peripherals
#define DRV_APB2_BASEADDR		0x40010000U				// Base address for APB2 peripherals
#define DRV_AHB1_BASEADDR		0x40020000U				// Base address for AHB1 peripherals
#define DRV_AHB2_BASEADDR		0x50000000U				// Base address for AHB2 peripherals

/*
 * Base Addresses of peripherals connected to AHB1 bus
 */

#define DRV_RCC_BASEADDR		0x40023800U				// Base address for RCC register
#define DRV_GPIOA_BASEADDR		0x40020000U				// Base address for GPIOA registers
#define DRV_GPIOB_BASEADDR		0x40020400U				// Base address for GPIOB registers
#define DRV_GPIOC_BASEADDR		0x40020800U				// Base address for GPIOC registers
#define DRV_GPIOD_BASEADDR		0x40020C00U				// Base address for GPIOD registers
#define DRV_GPIOE_BASEADDR		0x40021000U				// Base address for GPIOE registers
#define DRV_GPIOH_BASEADDR		0x40021C00U				// Base address for GPIOH registers

/*
 * Base Addresses of peripherals connected to APB2 bus
 */

#define DRV_SPI1_BASEADDR		0x40013000U				// Base address for SPI1 registers
#define DRV_USART1_BASEADDR		0x40011000U				// Base address for USART1 registers
#define DRV_USART6_BASEADDR		0x40014000U				// Base address for USART6 registers
#define DRV_EXTI_BASEADDR		0x40013C00U				// Base address for EXTI registers
#define DRV_SYSCFG_BASEADDR		0x40013800U				// Base address for SYSCFG registers

/*
 * Base Addresses of peripherals connected to APB1 bus
 */

#define DRV_I2C1_BASEADDR		0x40005400U				// Base address for I2C1 registers
#define DRV_I2C2_BASEADDR		0x40005800U				// Base address for I2C2 registers
#define DRV_I2C3_BASEADDR		0x40005C00U				// Base address for I2C3 registers
#define DRV_SPI2_BASEADDR		0x40003800U				// Base address for SPI2 registers
#define DRV_SPI3_BASEADDR		0x40003C00U				// Base address for SPI3 registers
#define DRV_USART2_BASEADDR		0x40004400U				// Base address for USART2 registers

/*
 * Macros for resetting peripherals connected to AHB1 bus
 */
#define GPIOA_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<0)); (pRCC->AHB1RSTR &= ~(1<<0)); } while(0) // Resetting GPIOA to its default state
#define GPIOB_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<1)); (pRCC->AHB1RSTR &= ~(1<<1)); } while(0) // Resetting GPIOB to its default state
#define GPIOC_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<2)); (pRCC->AHB1RSTR &= ~(1<<2)); } while(0) // Resetting GPIOC to its default state
#define GPIOD_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<3)); (pRCC->AHB1RSTR &= ~(1<<3)); } while(0) // Resetting GPIOD to its default state
#define GPIOE_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<4)); (pRCC->AHB1RSTR &= ~(1<<4)); } while(0) // Resetting GPIOE to its default state
#define GPIOH_REG_RESET() do{ (pRCC->AHB1RSTR |= (1<<7)); (pRCC->AHB1RSTR &= ~(1<<7)); } while(0) // Resetting GPIOH to its default state

/*
 * Macros for resetting peripherals connected to APB2 bus
 */

#define SPI1_REG_RESET()	do{ (pRCC->APB2RSTR |= (1<<12)); (pRCC->APB2RSTR &= ~(1<<12)); } while(0)				// Resetting SPI1 to its default state
#define USART1_REG_RESET()	do{ (pRCC->APB2RSTR |= (1<<4)); (pRCC->APB2RSTR &= ~(1<<4)); } while(0)					// Resetting USART1 to its default state
#define USART6_REG_RESET()	do{ (pRCC->APB2RSTR |= (1<<5)); (pRCC->APB2RSTR &= ~(1<<5)); } while(0)					// Resetting USART2 to its default state
#define SYSCFG_REG_RESET()	do{ (pRCC->APB2RSTR |= (1<<14)); (pRCC->APB2RSTR &= ~(1<<14)); } while(0)				// Resetting SYSCFG to its default state

/*
 * Macros for resetting peripherals connected to APB1 bus
 */

#define I2C1_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<21)); (pRCC->APB1RSTR &= ~(1<<21)); } while(0)				// Resetting I2C1 to its default state
#define I2C2_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<22)); (pRCC->APB1RSTR &= ~(1<<22)); } while(0)				// Resetting I2C2 to its default state
#define I2C3_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<23)); (pRCC->APB1RSTR &= ~(1<<23)); } while(0)				// Resetting I2C3 to its default state
#define SPI2_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<14)); (pRCC->APB1RSTR &= ~(1<<14)); } while(0)				// Resetting SPI2 to its default state
#define SPI3_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<15)); (pRCC->APB1RSTR &= ~(1<<15)); } while(0)				// Resetting SPI3 to its default state
#define USART2_REG_RESET()	do{ (pRCC->APB1RSTR |= (1<<17)); (pRCC->APB1RSTR &= ~(1<<17)); } while(0)				// Resetting USART2 to its default state


/************************************* peripheral register definition structures ***************************************/

/*
 * RCC (Reset and Clock Control) Register Definition Structure
 */

typedef struct
{
	volatile uint32_t CR;						// RCC clock control register					// Address offset 0x00
	volatile uint32_t PLLCFGR;					// RCC PLL configuration register				// Address offset 0x04
	volatile uint32_t CFGR;						// RCC clock configuration register				// Address offset 0x08
	volatile uint32_t CIR;						// RCC clock interrupt register					// Address offset 0x0C
	volatile uint32_t AHB1RSTR;					// RCC AHB1 peripheral reset register			// Address offset 0x10
	volatile uint32_t AHB2RSTR;					// RCC AHB2 peripheral reset register			// Address offset 0x14
	uint32_t RSVD1;								// Reserved										// Address offset 0x18
	uint32_t RSVD2;								// Reserved										// Address offset 0x1C
	volatile uint32_t APB1RSTR;					// RCC APB1 peripheral reset register			// Address offset 0x20
	volatile uint32_t APB2RSTR;					// RCC APB2 peripheral reset register			// Address offset 0x24
	uint32_t RSVD3;								// Reserved										// Address offset 0x28
	uint32_t RSVD4;								// Reserved										// Address offset 0x2C
	volatile uint32_t AHB1ENR;					// RCC AHB1 peripheral clock enable register	// Address offset 0x30
	volatile uint32_t AHB2ENR;					// RCC AHB2 peripheral clock enable register	// Address offset 0x34
	uint32_t RSVD5;								// Reserved										// Address offset 0x38
	uint32_t RSVD6;								// Reserved										// Address offset 0x3C
	volatile uint32_t APB1ENR;					// RCC APB1 peripheral clock enable register	// Address offset 0x40
	volatile uint32_t APB2ENR;					// RCC APB2 peripheral clock enable register	// Address offset 0x44
	uint32_t RSVD7;								// Reserved										// Address offset 0x48
	uint32_t RSVD8;								// Reserved										// Address offset 0x4C
	volatile uint32_t AHB1LPENR;				// RCC AHB1 peripheral clock enable in low power mode register	// Address offset 0x50
	volatile uint32_t AHB2LPENR;				// RCC AHB2 peripheral clock enable in low power mode register	// Address offset 0x54
	uint32_t RSVD9;								// Reserved														// Address offset 0x58
	uint32_t RSVD10;							// Reserved														// Address offset 0x5C
	volatile uint32_t APB1LPENR;				// RCC APB1 peripheral clock enable in low power mode register	// Address offset 0x60
	volatile uint32_t APB2LPENR;				// RCC APB2 peripheral clock enable in low power mode register	// Address offset 0x64
	uint32_t RSVD11;							// Reserved														// Address offset 0x68
	uint32_t RSVD12;							// Reserved														// Address offset 0x6C
	volatile uint32_t BDCR;						// RCC Backup domain control register							// Address offset 0x70
	volatile uint32_t CSR;						// RCC clock control & status register							// Address offset 0x74
	uint32_t RSVD13;							// Reserved														// Address offset 0x78
	uint32_t RSVD14;							// Reserved														// Address offset 0x7C
	volatile uint32_t SSCGR;					// RCC spread spectrum clock generation register				// Address offset 0x80
	volatile uint32_t PLLI2SCFGR;				// RCC PLLI2S configuration register							// Address offset 0x84
	uint32_t RSVD15;							// Reserved														// Address offset 0x88
	volatile uint32_t DCKCFGR;					// RCC Dedicated Clocks Configuration Register					// Address offset 0x8C
}RCC_regDef_t;

/*
 * RCC base addresses type-casted to RCC_regDef_t)
 */

#define pRCC		((RCC_regDef_t *)DRV_RCC_BASEADDR)								// Type-casted pointer for accessing RCC

/*****************************************************************************************************************************
 * EXTI (External Interrupt/Event Controller) Register Definition Structure
 */

typedef struct
{
	volatile uint32_t IMR;					// Interrupt mask register						// Address offset 0x00
	volatile uint32_t EMR;					// Event mask register							// Address offset 0x04
	volatile uint32_t RTSR;					// Rising trigger selection register			// Address offset 0x08
	volatile uint32_t FTSR;					// Falling trigger selection register			// Address offset 0x0C
	volatile uint32_t SWIER;				// Software interrupt event register			// Address offset 0x10
	volatile uint32_t PR;					// Pending register								// Address offset 0x14
}EXTI_regDef_t;

/*
 * EXTI base addresses type-casted to (EXTI_regDef_t *) type)
 */
#define pEXTI		((EXTI_regDef_t *)DRV_EXTI_BASEADDR)

/*
 * IRQ (Interrupt Request) Numbers of STM32F411xx MCU
 */
#define IRQ_NO_EXTI0		6
#define IRQ_NO_EXTI1		7
#define IRQ_NO_EXTI2		8
#define IRQ_NO_EXTI3		9
#define IRQ_NO_EXTI4		10
#define IRQ_NO_EXTI5_9		23
#define IRQ_NO_EXTI10_15	40
#define IRQ_NO_SPI1			35
#define IRQ_NO_SPI2			36
#define IRQ_NO_SPI3			51
#define IRQ_NO_I2C1_EV		31
#define IRQ_NO_I2C1_ER		32
#define IRQ_NO_I2C2_EV		33
#define IRQ_NO_I2C2_ER		34
#define IRQ_NO_I2C3_EV		72
#define IRQ_NO_I2C3_ER		73

/*
 * NVIC IRQ Priority Level Definitions
 */
#define NVIC_IRQ_PR0		0
#define NVIC_IRQ_PR1		1
#define NVIC_IRQ_PR2		2
#define NVIC_IRQ_PR3		3
#define NVIC_IRQ_PR4		4
#define NVIC_IRQ_PR5		5
#define NVIC_IRQ_PR6		6
#define NVIC_IRQ_PR7		7
#define NVIC_IRQ_PR8		8
#define NVIC_IRQ_PR9		9
#define NVIC_IRQ_PR10		10
#define NVIC_IRQ_PR11		11
#define NVIC_IRQ_PR12		12
#define NVIC_IRQ_PR13		13
#define NVIC_IRQ_PR14		14
#define NVIC_IRQ_PR15		15

/***************************************************************************************************************************
 * GPIO Register Definition Structure
 * To use this structure for any GPIO, use a pointer as below:
 * GPIO_regDef_t *pGPIOA = (GPIO_regDef_t *)DRV_GPIOA_BASEADDR
 ***************************************************************************************************************************/

typedef struct
{
	volatile uint32_t MODER;			// GPIO port mode register					// Address offset 0x00
	volatile uint32_t OTYPER;			// GPIO port output type register			// Address offset 0x04
	volatile uint32_t OSPEEDR;			// GPIO port output speed register			// Address offset 0x08
	volatile uint32_t PUPDR;			// GPIO port pull-up/pull-down register		// Address offset 0x0C
	volatile uint32_t IDR;				// GPIO port input data register			// Address offset 0x10
	volatile uint32_t ODR;				// GPIO port output data register			// Address offset 0x14
	volatile uint32_t BSRR;				// GPIO port bit set/reset register			// Address offset 0x18
	volatile uint32_t LCKR;				// GPIO port configuration lock register	// Address offset 0x1C
	volatile uint32_t AFRL;				// GPIO alternate function low register		// Address offset 0x20
	volatile uint32_t AFRH;				// GPIO alternate function high register	// Address offset 0x24
}GPIO_regDef_t;

/**
 * GPIO port definition (Peripheral base addresses type-casted to GPIO_regDef_t)
 * To use this definition for any GPIO port, use a pointer as below:
 * GPIO_regDef_t *pGPIOA = GPIOA
 */

#define pGPIOA		((GPIO_regDef_t *)DRV_GPIOA_BASEADDR)			// Type-casted pointer for accessing PortA
#define pGPIOB		((GPIO_regDef_t *)DRV_GPIOB_BASEADDR)			// Type-casted pointer for accessing PortB
#define pGPIOC		((GPIO_regDef_t *)DRV_GPIOC_BASEADDR)			// Type-casted pointer for accessing PortC
#define pGPIOD		((GPIO_regDef_t *)DRV_GPIOD_BASEADDR)			// Type-casted pointer for accessing PortD
#define pGPIOE		((GPIO_regDef_t *)DRV_GPIOE_BASEADDR)			// Type-casted pointer for accessing PortE
#define pGPIOH		((GPIO_regDef_t *)DRV_GPIOH_BASEADDR)			// Type-casted pointer for accessing PortH

/*
 * Returns Port Code for a given GPIO port
 */
#define GPIO_to_CODE(x)						  (	(x == pGPIOA)? 0:\
												(x == pGPIOB)? 1:\
												(x == pGPIOC)? 2:\
												(x == pGPIOD)? 3:\
												(x == pGPIOE)? 4:\
												(x == pGPIOH)? 7:0 )

/*
 * Clock Enable macros for GPIOx peripherals
 */

#define GPIOA_PCLK_EN()		(pRCC->AHB1ENR |= (1<<0))				// Clock enable for PortA
#define GPIOB_PCLK_EN()		(pRCC->AHB1ENR |= (1<<1))				// Clock enable for PortB
#define GPIOC_PCLK_EN()		(pRCC->AHB1ENR |= (1<<2))				// Clock enable for PortC
#define GPIOD_PCLK_EN()		(pRCC->AHB1ENR |= (1<<3))				// Clock enable for PortD
#define GPIOE_PCLK_EN()		(pRCC->AHB1ENR |= (1<<4))				// Clock enable for PortE
#define GPIOH_PCLK_EN()		(pRCC->AHB1ENR |= (1<<7))				// Clock enable for PortH

/*
 * Clock Disable macros for GPIOx peripherals
 */

#define GPIOA_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<0))				// Clock disable for PortA
#define GPIOB_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<1))				// Clock disable for PortB
#define GPIOC_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<2))				// Clock disable for PortC
#define GPIOD_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<3))				// Clock disable for PortD
#define GPIOE_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<4))				// Clock disable for PortE
#define GPIOH_PCLK_DI()		(pRCC->AHB1ENR &= ~(1<<7))				// Clock disable for PortH


/***********************************************************************************************************************
 * SPI Register Definition Structure
 * To use this structure for any SPI, use a pointer as below:
 * SPI_regDef_t *pSPI1 = (SPI_regDef_t *)DRV_SPI1_BASEADDR
 ***********************************************************************************************************************/

typedef struct
{
 	volatile uint32_t CR1;				// SPI control register 1					// Address offset 0x00
 	volatile uint32_t CR2;				// SPI control register 2					// Address offset 0x04
 	volatile uint32_t SR;				// SPI status register						// Address offset 0x08
 	volatile uint32_t DR;				// SPI data register						// Address offset 0x0C
 	volatile uint32_t CRCPR;			// SPI CRC polynomial register				// Address offset 0x10
 	volatile uint32_t RX_CRCR;			// SPI RX CRC register						// Address offset 0x14
 	volatile uint32_t TX_CRCR;			// SPI TX CRC register						// Address offset 0x18
 	volatile uint32_t CFGR;				// SPI_I2S configuration register			// Address offset 0x1C
 	volatile uint32_t PR;				// SPI_I2S prescaler register				// Address offset 0x20
}SPI_regDef_t;

/*
 * SPIx definition (SPI peripheral Base Address type-casted to (SPI_regDef_t *) type)
 */

#define pSPI1				(SPI_regDef_t *)DRV_SPI1_BASEADDR				// Type-casted pointer for accessing SPI1
#define pSPI2				(SPI_regDef_t *)DRV_SPI2_BASEADDR				// Type-casted pointer for accessing SPI2
#define pSPI3				(SPI_regDef_t *)DRV_SPI3_BASEADDR				// Type-casted pointer for accessing SPI3

/*
 * Clock Enable macros for SPIx peripherals
 */

#define SPI1_PCLK_EN()		(pRCC->APB2ENR |= (1<<12))				// Clock enable for SPI1
#define SPI2_PCLK_EN()		(pRCC->APB1ENR |= (1<<14))				// Clock enable for SPI2
#define SPI3_PCLK_EN()		(pRCC->APB1ENR |= (1<<15))				// Clock enable for SPI3

/*
 * Clock Disable macros for SPIx peripherals
 */

#define SPI1_PCLK_DI()		(pRCC->APB2ENR &= ~(1<<12))				// Clock disable for SPI1
#define SPI2_PCLK_DI()		(pRCC->APB1ENR &= ~(1<<14))				// Clock disable for SPI2
#define SPI3_PCLK_DI()		(pRCC->APB1ENR &= ~(1<<15))				// Clock disable for SPI3

/***********************************************************************************************************************
 * I2C Register Definition Structure
 * To use this structure for any I2C, use a pointer as below:
 * I2C_regDef_t *pI2C1 = (I2C_regDef_t *)DRV_I2C1_BASEADDR
 ***********************************************************************************************************************/

typedef struct
{
	volatile uint32_t CR1;				// I2C Control register 1
	volatile uint32_t CR2;				// I2C Control register 2
	volatile uint32_t OAR1;				// I2C Own address register 1
	volatile uint32_t OAR2;				// I2C Own address register 2
	volatile uint32_t DR;				// I2C Data register
	volatile uint32_t SR1;				// I2C Status register 1
	volatile uint32_t SR2;				// I2C Status register 2
	volatile uint32_t CCR;				// I2C Clock control register
	volatile uint32_t TRISE;			// I2C TRISE register
	volatile uint32_t FLTR;				// I2C FLTR register
}I2C_regDef_t;

/*
 *  I2Cx definition (I2C peripheral Base Address type-casted to (I2C_regDef_t *) type)
 */
#define pI2C1				(I2C_regDef_t *)DRV_I2C1_BASEADDR		// Type-casted pointer for accessing I2C1
#define pI2C2				(I2C_regDef_t *)DRV_I2C2_BASEADDR		// Type-casted pointer for accessing I2C2
#define pI2C3				(I2C_regDef_t *)DRV_I2C3_BASEADDR		// Type-casted pointer for accessing I2C3

/*
 * Clock Enable macros for I2Cx peripherals
 */

#define I2C1_PCLK_EN()		(pRCC->APB1ENR |= (1<<21))				// Clock enable for I2C1
#define I2C2_PCLK_EN()		(pRCC->APB1ENR |= (1<<22))				// Clock enable for I2C2
#define I2C3_PCLK_EN()		(pRCC->APB1ENR |= (1<<23))				// Clock enable for I2C3

/*
 * Clock Disable macros for I2Cx peripherals
 */

#define I2C1_PCLK_DI()		(pRCC->APB1ENR &= ~(1<<21))				// Clock disable for I2C1
#define I2C2_PCLK_DI()		(pRCC->APB1ENR &= ~(1<<22))				// Clock disable for I2C2
#define I2C3_PCLK_DI()		(pRCC->APB1ENR &= ~(1<<23))				// Clock disable for I2C3

/***********************************************************************************************************************
 * USART Register Definition Structure
 */

typedef struct
{
	volatile uint32_t SR;				// Status register
	volatile uint32_t DR;				// Data register
	volatile uint32_t BRR;				// Baud rate register
	volatile uint32_t CR1;				// Control register 1
	volatile uint32_t CR2;				// Control register 2
	volatile uint32_t CR3;				// Control register 3
	volatile uint32_t GTPR;				// Guard time and prescaler register
}USART_regDef_t;

/*
 *  USARTx definition (USART peripheral Base Address type-casted to (USART_regDef_t *) type)
 */
#define pUSART1				(USART_regDef_t *)DRV_USART1_BASEADDR	// Type-casted pointer for accessing USART1
#define pUSART2				(USART_regDef_t *)DRV_USART2_BASEADDR	// Type-casted pointer for accessing USART2
#define pUSART6				(USART_regDef_t *)DRV_USART6_BASEADDR	// Type-casted pointer for accessing USART6

/***************************************************************************************************************************
 * Clock Enable macros for USARTx peripherals
 */

#define USART1_PCLK_EN()	(pRCC->APB2ENR |= (1<<4))				// Clock enable for USART1
#define USART2_PCLK_EN()	(pRCC->APB1ENR |= (1<<17))				// Clock enable for USART2
#define USART6_PCLK_EN()	(pRCC->APB2ENR |= (1<<5))				// Clock enable for USART6

/*
 * Clock Disable macros for USARTx peripherals
 */

#define USART1_PCLK_DI()	(pRCC->APB2ENR &= ~(1<<4))				// Clock disable for USART1
#define USART2_PCLK_DI()	(pRCC->APB1ENR &= ~(1<<17))				// Clock disable for USART2
#define USART6_PCLK_DI()	(pRCC->APB2ENR &= ~(1<<5))				// Clock disable for USART6


/***********************************************************************************************************************
 * SYSCFG Register Definition Structure
 */

typedef struct
{
 	volatile uint32_t MEMRMP;				// SYSCFG memory remap register									// Address offset 0x00
 	volatile uint32_t PMC;					// SYSCFG peripheral mode configuration register				// Address offset 0x04
 	volatile uint32_t EXTICR[4];			// SYSCFG external interrupt configuration register 1			// Address offset 0x08 - 0x14
 	uint32_t RSVD[2];						// Reserved														// Address offset 0x18 - 0x1C
 	volatile uint32_t CMPCR;				// Compensation cell control register							// Address offset 0x20
}SYSCFG_regDef_t;

 /*
  * SYSCFG base addresses type-casted to (SYSCFG_regDef_t *) type)
  */
 #define pSYSCFG		((SYSCFG_regDef_t *)DRV_SYSCFG_BASEADDR)

/*
 * Clock Enable macros for SYSCFG peripherals
 */

#define SYSCFG_PCLK_EN()	(pRCC->APB2ENR |= (1<<14))				// Clock enable for SYSCFG

/*
 * Clock Disable macros for SYSCFG peripherals
 */

#define SYSCFG_PCLK_DI()	(pRCC->APB2ENR &= ~(1<<14))				// Clock disable for SYSCFG

/*
 * Some general macros
 */
#define ENABLE 				1
#define DISABLE 			0
#define SET 				1
#define RESET				0
#define GPIO_PIN_SET 		1
#define GPIO_PIN_RESET 		0
#define FLAG_SET			1
#define FLAG_RESET			0

#include <stm32f411xx_gpio_driver.h>
#include <stm32f411xx_spi_driver.h>
#include <stm32f411xx_i2c_driver.h>
#include <stm32f411xx_usart_driver.h>
#include <stm32f411xx_rcc_driver.h>

#endif /* INC_STM32F411XX_H_ */
