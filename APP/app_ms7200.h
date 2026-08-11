#ifndef _APP_MS7200_H
#define _APP_MS7200_H

#include "mculib_common.h"
#include "ms7200.h"

VOID app_ms7200_init(VOID);
VOID app_ms7200_service(VOID);
BOOL app_ms7200_is_valid(VOID);
BOOL app_ms7200_get_input_timing(VIDEOTIMING_T *ptTiming);
BOOL app_ms7200_get_input_vic(UINT8 *pu8Vic);
VOID app_ms7200_adjust_output_phase(UINT16 u16Pixclk);

#endif
