/**
******************************************************************************
* @file    mculib_peripheral.h
* @author  Weiwei Cheng
* @version V1.0.0
* @date    14-Aug-2020
* @brief   This file defines the peripheral interface driver function.  
*
* Copyright (c) 2018, MacroSilicon Technology Co.,Ltd.   
******************************************************************************/
#ifndef __MCULIB_PERIPHERAL_H
#define __MCULIB_PERIPHERAL_H
#include "mculib_common.h"

VOID mculib_led_init(VOID);
#define LED_IN(x)

//reset for macrosilicon chip
VOID mculib_chip_reset(VOID);
VOID mculib_oled_reset(VOID);
VOID mculib_video_oe_after_oled_init(VOID);
VOID mculib_9601A_chip_reset(VOID);

#endif

