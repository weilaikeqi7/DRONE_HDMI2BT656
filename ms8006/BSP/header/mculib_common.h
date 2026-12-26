/**
******************************************************************************
* @file    mculib_common.h
* @author  Weiwei Cheng
* @version V1.0.0
* @date    14-Aug-2020
* @brief   This file contains all header files.  
*
* Copyright (c) 2020, MacroSilicon Technology Co.,Ltd.   
******************************************************************************/
#ifndef __MCULIB_COMMON_H
#define __MCULIB_COMMON_H

//
#include "string.h"

#include "HW32l003_hal_conf.h"
#include "HW32l003_hal.h"
#include "mculib_config.h"
#include "mculib_typedef.h"
#include "mculib_gpio.h"
#include "mculib_timer.h"
#include "mculib_iap.h"
#include "mculib_spi.h"

//application layer header file
#include "mculib_i2c.h"
#include "mculib_peripheral.h"

#define LOG(X)
#define LOG1(X, Y)
#define LOG2(X, Y)

#endif
