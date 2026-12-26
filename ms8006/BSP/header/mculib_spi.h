#ifndef _MCULIB_SPI_h
#define _MCULIB_SPI_h

#include "HW32l003_hal.h"
#include "mculib_typedef.h"

#define SCK_PORT     (GPIOC)
#define MOSI_PORT 	 (GPIOC)
#define MISO_PORT	 (GPIOC)
#define CSN_PORT	 (GPIOC)

#define SCK_PIN   		(GPIO_PIN_5)
#define MOSI_PIN  		(GPIO_PIN_3)
#define MISO_PIN  		(GPIO_PIN_4)
#define CSN_PIN 		(GPIO_PIN_6)


#define SPI_SCK_HIGH         HAL_GPIO_WritePin(SCK_PORT, SCK_PIN, GPIO_PIN_SET)		//PORT_SetBits(SCK_PORT, SCK_PIN)
#define SPI_MOSI_HIGH        HAL_GPIO_WritePin(MOSI_PORT, MOSI_PIN, GPIO_PIN_SET)	//PORT_SetBits(MOSI_PORT, MOSI_PIN)
#define SPI_CSN_HIGH         HAL_GPIO_WritePin(CSN_PORT, CSN_PIN, GPIO_PIN_SET)		//PORT_SetBits(CSN_PORT, CSN_PIN)

#define SPI_SCK_LOW          HAL_GPIO_WritePin(SCK_PORT, SCK_PIN, GPIO_PIN_RESET)	//PORT_ResetBits(SCK_PORT, SCK_PIN)
#define SPI_MOSI_LOW         HAL_GPIO_WritePin(MOSI_PORT, MOSI_PIN, GPIO_PIN_RESET)	//PORT_ResetBits(MOSI_PORT, MOSI_PIN)
#define SPI_CSN_LOW          HAL_GPIO_WritePin(CSN_PORT, CSN_PIN, GPIO_PIN_RESET)	//PORT_ResetBits(CSN_PORT, CSN_PIN)
		
#define SCK(x)			(x) ? (SPI_SCK_HIGH) : (SPI_SCK_LOW)
#define MOSI(x) 		(x) ? (SPI_MOSI_HIGH) : (SPI_MOSI_LOW)
#define CSN(x)  		(x) ? (SPI_CSN_HIGH) : (SPI_CSN_LOW)
#define MISO    		HAL_GPIO_ReadPin(MISO_PORT, MISO_PIN)	//PORT_GetBit(MISO_PORT, MISO_PIN)


#define     GS2971A_SPI_W              0x0000
#define     GS2971A_SPI_R              0x8000

VOID mculib_spi_init(VOID);
VOID gs2971a_spi_w_reg_byte(UINT16 u16_addr, UINT16 u16_val);
VOID gs2971a_spi_r_reg_byte(UINT16 u16_addr, UINT16 *u16_val);
VOID gs2971a_spi_r_reg_bytes(UINT16 u16_addr, UINT16 *u16_val, UINT8 u8_num);
#endif
