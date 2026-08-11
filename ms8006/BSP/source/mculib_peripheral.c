/**
******************************************************************************
* @file    mculib_peripheral.c
* @author  Weiwei Cheng
* @version V1.0.0
* @date    14-Aug-2020
* @brief   This file is the peripheral interface source code.  
*
* Copyright (c) 2018, MacroSilicon Technology Co.,Ltd.   
******************************************************************************/
#include "..\header\mculib_common.h"

// chip reset port.
#define MS7210_RESET_PORT     		(GPIOD) // config by user
// chip reset pin
#define MS7210_RESET_PIN      		(GPIO_PIN_3)
// chip reset port.
#define MS1824_RESET_PORT     		(GPIOC) // config by user
// chip reset pin
#define MS1824_RESET_PIN      		(GPIO_PIN_6)

#define VIDEO_IR_OE_PORT          (GPIOA)
#define VIDEO_IR_OE_PIN           (GPIO_PIN_2)
#define VIDEO_MS1824_OE_PORT      (GPIOC)
#define VIDEO_MS1824_OE_PIN       (GPIO_PIN_5)
#define VIDEO_I2C_SEL_PORT        (GPIOA)
#define VIDEO_I2C_SEL_PIN         (GPIO_PIN_1)
#define OLED_RST_PORT             (GPIOD)
#define OLED_RST_PIN              (GPIO_PIN_5)

//reset for macrosilicon chip
VOID mculib_ms7210_reset(VOID)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = MS7210_RESET_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    muclib_gpio_init(MS7210_RESET_PORT, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(MS7210_RESET_PORT, MS7210_RESET_PIN, GPIO_PIN_RESET);
    mculib_delay_ms(100);
    HAL_GPIO_WritePin(MS7210_RESET_PORT, MS7210_RESET_PIN, GPIO_PIN_SET);
}
VOID mculib_ms1824_reset(VOID)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = MS1824_RESET_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    muclib_gpio_init(MS1824_RESET_PORT, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(MS1824_RESET_PORT, MS1824_RESET_PIN, GPIO_PIN_RESET);
    mculib_delay_ms(100);
    HAL_GPIO_WritePin(MS1824_RESET_PORT, MS1824_RESET_PIN, GPIO_PIN_SET);
}

VOID mculib_oled_reset(VOID)
{
    HAL_GPIO_WritePin(OLED_RST_PORT, OLED_RST_PIN, GPIO_PIN_RESET);
    mculib_delay_ms(100);
    HAL_GPIO_WritePin(OLED_RST_PORT, OLED_RST_PIN, GPIO_PIN_SET);
    mculib_delay_ms(100);
}

VOID mculib_video_oe_after_oled_init(VOID)
{
    HAL_GPIO_WritePin(VIDEO_MS1824_OE_PORT, VIDEO_MS1824_OE_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(VIDEO_IR_OE_PORT, VIDEO_IR_OE_PIN, GPIO_PIN_RESET);
}

static VOID mculib_video_switch_init(VOID)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.OpenDrain = GPIO_PUSHPULL;

    GPIO_InitStruct.Pin = VIDEO_IR_OE_PIN;
    muclib_gpio_init(VIDEO_IR_OE_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(VIDEO_IR_OE_PORT, VIDEO_IR_OE_PIN, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = OLED_RST_PIN;
    muclib_gpio_init(OLED_RST_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(OLED_RST_PORT, OLED_RST_PIN, GPIO_PIN_SET);

    GPIO_InitStruct.Pin = VIDEO_MS1824_OE_PIN;
    muclib_gpio_init(VIDEO_MS1824_OE_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(VIDEO_MS1824_OE_PORT, VIDEO_MS1824_OE_PIN, GPIO_PIN_SET);

    GPIO_InitStruct.Pin = VIDEO_I2C_SEL_PIN;
    muclib_gpio_init(VIDEO_I2C_SEL_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(VIDEO_I2C_SEL_PORT, VIDEO_I2C_SEL_PIN, GPIO_PIN_RESET);
}

VOID mculib_chip_reset(VOID)
{
    mculib_video_switch_init();
	mculib_ms1824_reset();
    mculib_ms7210_reset();
}
VOID mculib_led_init(VOID)
{
}

VOID mculib_LED_control(UINT8 u8_channel)
{
//	switch(u8_channel)
//	{
//		case 0:
//			HAL_GPIO_WritePin(HDMI_LED_PORT, HDMI_LED_PIN, GPIO_PIN_RESET);
//			HAL_GPIO_WritePin(VGA_LED_PORT, VGA_LED_PIN, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(CVBS_LED_PORT, CVBS_LED_PIN, GPIO_PIN_SET);
//		break;
//		case 1:
//			HAL_GPIO_WritePin(VGA_LED_PORT, VGA_LED_PIN, GPIO_PIN_RESET);
//			HAL_GPIO_WritePin(HDMI_LED_PORT, HDMI_LED_PIN, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(CVBS_LED_PORT, CVBS_LED_PIN, GPIO_PIN_SET);
//		break;
//		case 2:
//			HAL_GPIO_WritePin(CVBS_LED_PORT, CVBS_LED_PIN, GPIO_PIN_RESET);
//			HAL_GPIO_WritePin(HDMI_LED_PORT, HDMI_LED_PIN, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(VGA_LED_PORT, VGA_LED_PIN, GPIO_PIN_SET);
//		break;
//		default:
//			break;
//	}
}
