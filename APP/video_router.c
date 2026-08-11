#include "video_router.h"
#include "app_ms7200.h"
#include "app_oled.h"
#include "ms1824.h"

#define MS1824_VENDOR_OUTPUT_VIC    VFMT_CEA_21_720x576I_50HZ
#define OLED_LOGICAL_WIDTH          720
#define OLED_LOGICAL_HEIGHT         576
#define VIDEO_TOP_BORDER            86
#define VIDEO_CONTENT_HEIGHT        (OLED_LOGICAL_HEIGHT - (VIDEO_TOP_BORDER * 2))
#define HDMI_DVO_SETTLE_POLLS       2

#define VIDEO_SOURCE_IR             0
#define VIDEO_SOURCE_HDMI           1
#define VIDEO_SOURCE_NONE           2
#define VIDEO_SOURCE_INVALID        0xFF

#define ROUTE_IR_OE_PORT            GPIOA
#define ROUTE_IR_OE_PIN             GPIO_PIN_2
#define ROUTE_MS1824_OE_PORT        GPIOC
#define ROUTE_MS1824_OE_PIN         GPIO_PIN_5
#define ROUTE_I2C_SEL_PORT          GPIOA
#define ROUTE_I2C_SEL_PIN           GPIO_PIN_1
#define HDMI_LED_PORT               GPIOD
#define HDMI_LED_PIN                GPIO_PIN_4
#define IR_DETECT_PORT              GPIOD
#define IR_DETECT_PIN               GPIO_PIN_6

extern MISCTIMING_T __CODE g_arrTimingTable[];
extern UINT8 get_timing_table_size(VOID);

static BOOL g_b_ms1824_ready = FALSE;
static BOOL g_b_hdmi_configured = FALSE;
static UINT8 g_u8_hdmi_settle_polls = 0;
static UINT8 g_u8_last_input_vic = VFMT_INVALID;
static UINT8 g_u8_active_source = 0xFF;
static VIDEOTIMING_T g_t_input_timing;
static VIDEOTIMING_T g_t_output_timing;
static MS1824DIGITALPORTCFG_T g_t_input_digital;
static MS1824DIGITALPORTCFG_T g_t_output_digital;

static VOID _route_gpio_init(VOID)
{
    GPIO_InitTypeDef tGpio = {0};

    tGpio.Mode = GPIO_MODE_OUTPUT;
    tGpio.Pull = GPIO_NOPULL;
    tGpio.OpenDrain = GPIO_PUSHPULL;
    tGpio.SlewRate = GPIO_SLEW_RATE_HIGH;
    tGpio.DrvStrength = GPIO_DRV_STRENGTH_HIGH;

    tGpio.Pin = ROUTE_IR_OE_PIN;
    muclib_gpio_init(ROUTE_IR_OE_PORT, &tGpio);
    tGpio.Pin = ROUTE_MS1824_OE_PIN;
    muclib_gpio_init(ROUTE_MS1824_OE_PORT, &tGpio);
    tGpio.Pin = ROUTE_I2C_SEL_PIN;
    muclib_gpio_init(ROUTE_I2C_SEL_PORT, &tGpio);
    tGpio.Pin = HDMI_LED_PIN;
    muclib_gpio_init(HDMI_LED_PORT, &tGpio);

    tGpio.Mode = GPIO_MODE_INPUT;
    tGpio.Pull = GPIO_NOPULL;
    tGpio.Pin = IR_DETECT_PIN;
    muclib_gpio_init(IR_DETECT_PORT, &tGpio);

    HAL_GPIO_WritePin(HDMI_LED_PORT, HDMI_LED_PIN, GPIO_PIN_SET);
}

static BOOL _route_ir_is_valid(VOID)
{
    return HAL_GPIO_ReadPin(IR_DETECT_PORT, IR_DETECT_PIN) == GPIO_PIN_RESET;
}

static VOID _route_set_pins(UINT8 u8Source)
{
    if (u8Source == VIDEO_SOURCE_IR)
    {
        HAL_GPIO_WritePin(ROUTE_IR_OE_PORT,
                          ROUTE_IR_OE_PIN,
                          GPIO_PIN_RESET);
        HAL_GPIO_WritePin(ROUTE_MS1824_OE_PORT,
                          ROUTE_MS1824_OE_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(ROUTE_I2C_SEL_PORT,
                          ROUTE_I2C_SEL_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(HDMI_LED_PORT,
                          HDMI_LED_PIN,
                          GPIO_PIN_SET);
    }
    else if (u8Source == VIDEO_SOURCE_HDMI)
    {
        HAL_GPIO_WritePin(ROUTE_IR_OE_PORT,
                          ROUTE_IR_OE_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(ROUTE_MS1824_OE_PORT,
                          ROUTE_MS1824_OE_PIN,
                          GPIO_PIN_RESET);
        HAL_GPIO_WritePin(ROUTE_I2C_SEL_PORT,
                          ROUTE_I2C_SEL_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(HDMI_LED_PORT,
                          HDMI_LED_PIN,
                          GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(ROUTE_IR_OE_PORT,
                          ROUTE_IR_OE_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(ROUTE_MS1824_OE_PORT,
                          ROUTE_MS1824_OE_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(ROUTE_I2C_SEL_PORT,
                          ROUTE_I2C_SEL_PIN,
                          GPIO_PIN_SET);
        HAL_GPIO_WritePin(HDMI_LED_PORT,
                          HDMI_LED_PIN,
                          GPIO_PIN_SET);
    }
}

static VOID _route_select_source(UINT8 u8Source)
{
    if (g_u8_active_source == u8Source)
    {
        return;
    }

    _route_set_pins(u8Source);
    if (u8Source == VIDEO_SOURCE_NONE)
    {
        app_oled_sleep();
        g_u8_active_source = u8Source;
        return;
    }

    mculib_delay_ms(50);
    app_oled_init((u8Source == VIDEO_SOURCE_HDMI) ?
                  OLED_INPUT_720X576I : OLED_INPUT_768X576I);
    g_u8_active_source = u8Source;
}

static VOID _reset_hdmi_state(VOID)
{
    g_b_hdmi_configured = FALSE;
    g_u8_hdmi_settle_polls = 0;
    g_u8_last_input_vic = VFMT_INVALID;
}

static VOID _route_select_ir_or_sleep(BOOL bIrValid)
{
    _route_select_source(bIrValid ? VIDEO_SOURCE_IR : VIDEO_SOURCE_NONE);
}

static BOOL _ms1824_core_init(VOID)
{
    MS1824INI_T tInit;

    mculib_i2c_mux(0);
    (VOID)ms1824_check_existed();
    ms1824_switch_id(0xB2);

    tInit.u32fosc = 27000000UL;
    tInit.u32memclock = 162000000UL;
    tInit.u32memdesity = 8000000UL;
    ms1824_set_parameters(&tInit);
    ms1824_set_user_timing_table((MISCTIMING_T *)g_arrTimingTable,
                                 get_timing_table_size());

    ms1824_uninit();
    return ms1824_init(1, 255) == MS1824ERR_OK;
}

static VOID _ms1824_config_hdmi_input_port(VOID)
{
    MS1824VIDEOPORTCFG_T tInput;

    g_t_input_digital.u8flag = 0x00;
    g_t_input_digital.u8DEChannel = MS1824_DE1;
    g_t_input_digital.u8CLKChannel = MS1824_CLKO;
    g_t_input_digital.u8SyncChannel = MS1824_SYNC2;
    g_t_input_digital.u8BitDepth = MS1824_16BITS;
    g_t_input_digital.u8StartPin = 16;
    g_t_input_digital.u8DataRate = MS1824_SDR;
    g_t_input_digital.u8ClrSpace = MS1824_YUV601;
    g_t_input_digital.u8ITU = MS1824_HSVSDE;
    g_t_input_digital.u8Phase = 0x00;
    g_t_input_digital.u8BITS07 = MS1824_NONE;
    g_t_input_digital.u8BITS815 = MS1824_SVIDEO_C;
    g_t_input_digital.u8BITS1624 = MS1824_SVIDEO_Y;
    g_t_input_digital.u8SyncSwap = MS1824_SYNCSWAP_DEHSVS;

    tInput.u8Port = MS1824VP_DV;
    tInput.pVPCfg = (VOID *)&g_t_input_digital;
    ms1824_config_input_video1_port(&tInput);
}

static VOID _ms1824_config_oled_output_port(VOID)
{
    MS1824VIDEOPORTCFG_T tOutput;

    g_t_output_digital.u8flag = MS1824_BITFLIP | 8;
    g_t_output_digital.u8DEChannel = MS1824_DENONE;
    g_t_output_digital.u8CLKChannel = MS1824_CLKI;
    g_t_output_digital.u8SyncChannel = MS1824_SYNC0;
    g_t_output_digital.u8BitDepth = MS1824_8BITS;
    g_t_output_digital.u8StartPin = 0;
    g_t_output_digital.u8DataRate = MS1824_SDR;
    g_t_output_digital.u8ClrSpace = MS1824_YUV601;
    g_t_output_digital.u8ITU = MS1824_BT656;
    g_t_output_digital.u8Phase = 0x00;
    g_t_output_digital.u8BITS07 = MS1824_NONE;
    g_t_output_digital.u8BITS815 = MS1824_NONE;
    g_t_output_digital.u8BITS1624 = MS1824_CVBS;
    g_t_output_digital.u8SyncSwap = MS1824_SYNCSWAP_DEHSVS;

    tOutput.u8Port = MS1824VP_DV;
    tOutput.pVPCfg = (VOID *)&g_t_output_digital;
    ms1824_config_output_video_port(&tOutput);
}

static VOID _ms1824_config_oled_output_timing(VOID)
{
    MS1824VIDEOOUTTIMCFG_T tOutputTiming;

    ms1824_get_std_timing(MS1824_VENDOR_OUTPUT_VIC, &g_t_output_timing);

    tOutputTiming.u8Port = MS1824VP_DV;
    tOutputTiming.u8vic = MS1824_VENDOR_OUTPUT_VIC;
    tOutputTiming.pVPCfg = (VOID *)&g_t_output_digital;
    tOutputTiming.ptTiming = &g_t_output_timing;
    ms1824_set_output_timing(&tOutputTiming);
}

static VOID _ms1824_set_output_window(VOID)
{
    WINBORDER_T tVideo1Window;
    WINBORDER_T tVideo2Window = {0};

    tVideo1Window.left = g_t_output_timing.u16_hoffset;
    tVideo1Window.right = tVideo1Window.left +
                          g_t_output_timing.u16_hactive;
    tVideo1Window.top = g_t_output_timing.u16_voffset +
                        VIDEO_TOP_BORDER;
    tVideo1Window.bottom = tVideo1Window.top +
                           VIDEO_CONTENT_HEIGHT;

    ms1824_set_video2_alpha_ratio(0x00);
    ms1824_set_video_window(MS1824_VIDEO2, &tVideo2Window);
    ms1824_set_video_window(MS1824_VIDEO1, &tVideo1Window);
}

static UINT16 _min3(UINT16 u16A, UINT16 u16B, UINT16 u16C)
{
    UINT16 u16Min = (u16A < u16B) ? u16A : u16B;
    return (u16Min < u16C) ? u16Min : u16C;
}

static VOID _ms1824_set_scaler(VOID)
{
    MS1824SCALER_T tScaler;

    tScaler.tInSize.u16_h = g_t_input_timing.u16_hactive;
    tScaler.tInSize.u16_v = g_t_input_timing.u16_vactive;
    tScaler.tOutSize.u16_h = OLED_LOGICAL_WIDTH;
    tScaler.tOutSize.u16_v = VIDEO_CONTENT_HEIGHT;
    tScaler.tMemSize.u16_h = _min3(tScaler.tInSize.u16_h,
                                    tScaler.tOutSize.u16_h,
                                    1280);
    tScaler.tMemSize.u16_v = _min3(tScaler.tInSize.u16_v,
                                    tScaler.tOutSize.u16_v,
                                    1080);
    ms1824_set_video_scaler(&tScaler, NULL);
}

static UINT8 _select_input_vic(const VIDEOTIMING_T *ptTiming)
{
    UINT8 u8Vic = 0;

    if (app_ms7200_get_input_vic(&u8Vic) && u8Vic != 0)
    {
        return u8Vic;
    }

    return ms1824_match_std_timing((VIDEOTIMING_T *)ptTiming);
}

static BOOL _configure_hdmi_video(VOID)
{
    VIDEOTIMING_T tHdmiTiming;
    UINT8 u8InputVic;

    if (!app_ms7200_get_input_timing(&tHdmiTiming))
    {
        return FALSE;
    }

    g_t_input_timing = tHdmiTiming;
    u8InputVic = _select_input_vic(&g_t_input_timing);
    if (g_b_hdmi_configured && g_u8_last_input_vic == u8InputVic)
    {
        return TRUE;
    }

    mculib_i2c_mux(0);
    app_ms7200_adjust_output_phase(g_t_input_timing.u16_pixclk);
    ms1824_set_input_timing(MS1824_VIDEO1,
                            MS1824VP_DV,
                            &g_t_input_timing,
                            u8InputVic);
    _ms1824_set_scaler();
    ms1824_display_trigger();

    g_u8_last_input_vic = u8InputVic;
    g_b_hdmi_configured = TRUE;
    return TRUE;
}

VOID video_router_init(VOID)
{
    BOOL bIrValid;

    _route_gpio_init();
    bIrValid = _route_ir_is_valid();
    g_u8_active_source = VIDEO_SOURCE_INVALID;
    _route_select_ir_or_sleep(bIrValid);

    g_b_ms1824_ready = _ms1824_core_init();
    if (!g_b_ms1824_ready)
    {
        return;
    }

    _ms1824_config_hdmi_input_port();
    _ms1824_config_oled_output_port();
    _ms1824_config_oled_output_timing();
    _ms1824_set_output_window();
    ms1824_display_trigger();

    _reset_hdmi_state();
}

VOID video_router_service(VOID)
{
    BOOL bIrValid = _route_ir_is_valid();

    if (!g_b_ms1824_ready)
    {
        _route_select_ir_or_sleep(bIrValid);
        return;
    }

    if (!app_ms7200_is_valid())
    {
        _reset_hdmi_state();
        _route_select_ir_or_sleep(bIrValid);
        return;
    }

    if (!g_b_hdmi_configured &&
        g_u8_hdmi_settle_polls < HDMI_DVO_SETTLE_POLLS)
    {
        g_u8_hdmi_settle_polls++;
        _route_select_ir_or_sleep(bIrValid);
        return;
    }

    if (_configure_hdmi_video())
    {
        _route_select_source(VIDEO_SOURCE_HDMI);
    }
    else
    {
        _reset_hdmi_state();
        _route_select_ir_or_sleep(bIrValid);
    }
}
