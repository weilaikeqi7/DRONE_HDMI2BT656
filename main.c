#include "mculib_common.h"
#include "app_ms7200.h"
#include "video_router.h"

static VOID system_init(VOID)
{
    mculib_clock_init();
    mculib_timer_config_ms(TIMER_BASE_10MS);
    mculib_i2c_init();
    mculib_chip_reset();
}

int main(VOID)
{
    system_init();
    mculib_delay_ms(10);

    video_router_init();
    mculib_delay_ms(10);

    app_ms7200_init();
    mculib_delay_ms(50);
    video_router_service();

    while (1)
    {
        if (g_u16_sys_timer >= SYS_TIMEOUT_100MS)
        {
            app_ms7200_service();
            video_router_service();
            g_u16_sys_timer = 0;
        }
    }
}
