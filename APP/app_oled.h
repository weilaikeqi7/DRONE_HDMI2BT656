#ifndef _APP_OLED_H
#define _APP_OLED_H

#include "mculib_common.h"

typedef enum
{
    OLED_INPUT_768X576I = 0,
    OLED_INPUT_720X576I
} OLED_INPUT_MODE_T;

VOID app_oled_init(OLED_INPUT_MODE_T eMode);
VOID app_oled_sleep(VOID);

#endif
