#include "mculib_common.h"

VOID mculib_spi_init(VOID)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
    GPIO_InitStruct.Pin = SCK_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OpenDrain = GPIO_OPENDRAIN;
    muclib_gpio_init(SCK_PORT, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = CSN_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OpenDrain = GPIO_OPENDRAIN;
	muclib_gpio_init(CSN_PORT, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = MOSI_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OpenDrain = GPIO_OPENDRAIN;
	muclib_gpio_init(MOSI_PORT, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = MOSI_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.OpenDrain = GPIO_OPENDRAIN;
	muclib_gpio_init(MISO_PORT, &GPIO_InitStruct);
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief      通过SPI写一个byte,同时读取一个byte
//  @param      u16_byte        发送的数据    
//  @return     uint16       return 返回status状态
//  @since      v1.0
//  Sample usage:
//-------------------------------------------------------------------------------------------------------------------
UINT8 gs2971a_spi_wr_byte(UINT16 u16_byte)
{
    UINT8 i;
	
    for(i = 0; i < 16; i ++)
    {
        MOSI(u16_byte & 0x8000);
        u16_byte <<= 1;
		SCK (0);
        SCK (1);
		u16_byte |= MISO; 
    }	
    return(u16_byte);                                      		
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief      将val写入cmd对应的寄存器地址,同时返回status字节
//  @param      u16_addr         命令字
//  @param      u16_val         待写入寄存器的数值
//  @since      v1.0
//  Sample usage:
//-------------------------------------------------------------------------------------------------------------------
void gs2971a_spi_w_reg_byte(UINT16 u16_addr, UINT16 u16_val)
{
    CSN (0);
    u16_addr |= GS2971A_SPI_W;
    gs2971a_spi_wr_byte(u16_addr);                      	
    gs2971a_spi_wr_byte(u16_val);                               	
    CSN (1);                                    	
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief      读取cmd所对应的寄存器地址
//  @param      u16_addr         命令字
//  @param      *u16_val        存储读取的数据地址
//  @since      v1.0
//  Sample usage:
//-------------------------------------------------------------------------------------------------------------------
void gs2971a_spi_r_reg_byte(UINT16 u16_addr, UINT16 *u16_val)
{
    CSN (0);
    u16_addr |= GS2971A_SPI_R;
    gs2971a_spi_wr_byte(u16_addr);                               	
    *u16_val = gs2971a_spi_wr_byte(0);                           	
    CSN (1);                                    	
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief      读取cmd所对应的寄存器地址
//  @param      u16_addr         命令字
//  @param      *u16_val        存储读取的数据地址
//  @param      num         读取的数量
//  @since      u8_v1.0
//  Sample usage:
//-------------------------------------------------------------------------------------------------------------------
void gs2971a_spi_r_reg_bytes(UINT16 u16_addr, UINT16 *u16_val, UINT8 u8_num)
{
    UINT16 i;
    CSN (0);
    u16_addr |= GS2971A_SPI_R;
    gs2971a_spi_wr_byte(u16_addr);                      	            
    for(i=0; i<u8_num; i++)	
        u16_val[i] = gs2971a_spi_wr_byte(0);                      	
    CSN (1);                                    		
}




