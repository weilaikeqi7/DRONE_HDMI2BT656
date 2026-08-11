#include "mculib_common.h"
#include "ms7200.h"
#include "ms7200_mpi.h"
#include "app_ms7200.h"

#define RX_STABLE_TIMEOUT          2
#define MS7200_BOARD_I2C_ADDR      0x56
#define MS7200_BOARD_I2C_ADDR_B2   0xB2

#define MS7200_BOARD_DVO_DATA_RATE DVOUT_DR_MODE_SDR
#define MS7200_BOARD_DVO_SYNC_MODE DVOUT_SY_MODE_HSVSDE

/*
 * Schematic connection:
 *   MS7200 D0..D7   -> MS1824 DIO16..DIO23
 *   MS7200 D8..D15  -> MS1824 DIO24..DIO31
 *   MS7200 D16..D23 -> NC
 *
 * MS1824 supports 16-bit YUV422 with external synchronization, while its
 * BT.1120 input is limited to the 8-bit mode.  Use the board-routed
 * DE/HS/VS/PCLK signals for this 16-bit link.
 */
static DVOUT_CONFIG_T g_t_dvout_config =
{
    DVOUT_CS_MODE_YUV422,
    DVOUT_BW_MODE_16_24BIT,
    MS7200_BOARD_DVO_DATA_RATE,
    MS7200_BOARD_DVO_SYNC_MODE
};

static UINT8 g_u8_hdcp_ksv[5] =
{
    0xC5, 0xE3, 0x7E, 0x1A, 0x88
};

static UINT8 g_u8_hdcp_key[280] =
{
    0xFD, 0x36, 0x27, 0xDD, 0x61, 0xA8, 0x26, 0xA4,
    0x38, 0x36, 0x6D, 0x8B, 0xC0, 0xEC, 0x53, 0xC6,
    0xBC, 0x10, 0xB6, 0xA5, 0x3D, 0x68, 0x88, 0x63,
    0xB0, 0xF6, 0x5D, 0x32, 0x77, 0x68, 0x68, 0x50,
    0x96, 0x22, 0xA2, 0xB3, 0x21, 0x92, 0xB3, 0xF5,
    0xFA, 0xEE, 0x72, 0x78, 0x2A, 0xA9, 0xA5, 0x41,
    0xC1, 0x9F, 0x91, 0x5A, 0x55, 0x45, 0xF0, 0x18,
    0xB0, 0xD8, 0x32, 0xB9, 0xC5, 0x1A, 0x46, 0x02,
    0xA0, 0xE0, 0xDB, 0xF1, 0x77, 0x48, 0x6F, 0x12,
    0xBB, 0xCB, 0x27, 0x40, 0xA6, 0x2D, 0x80, 0x5B,
    0x51, 0x4F, 0x23, 0x71, 0x83, 0xC6, 0x97, 0x4A,
    0xE9, 0x2D, 0x47, 0xA6, 0xD9, 0x83, 0x03, 0x9F,
    0x8C, 0xE1, 0x15, 0xC4, 0x4D, 0x7F, 0x50, 0x58,
    0x20, 0x25, 0x90, 0xCF, 0x71, 0x1F, 0x4C, 0x67,
    0x53, 0x2E, 0x33, 0xB8, 0xD3, 0xA6, 0x33, 0x88,
    0xA7, 0xD8, 0xE6, 0x60, 0x4C, 0x32, 0x17, 0x31,
    0x3A, 0xF2, 0x2C, 0xAE, 0xB5, 0x46, 0x04, 0xD0,
    0xEA, 0x74, 0x99, 0x03, 0xDB, 0x5D, 0x81, 0x5C,
    0xBE, 0xDB, 0xC9, 0x99, 0xD5, 0x89, 0x9E, 0xBE,
    0xA8, 0x5A, 0xD2, 0x79, 0x92, 0x97, 0x90, 0xFD,
    0xBF, 0x06, 0x16, 0xD2, 0xAE, 0x96, 0xDB, 0x40,
    0xED, 0xF3, 0xE0, 0x85, 0x90, 0xA0, 0x32, 0x08,
    0x7B, 0xEB, 0xFF, 0x8F, 0xEF, 0x48, 0x9E, 0x7A,
    0x34, 0x54, 0x4B, 0x43, 0x48, 0xF5, 0x86, 0xD7,
    0x23, 0xDE, 0x09, 0x38, 0x4A, 0x65, 0x23, 0x44,
    0xD2, 0x32, 0x60, 0x71, 0xA1, 0x95, 0xAD, 0x81,
    0xBA, 0xB7, 0x74, 0xD5, 0x66, 0x75, 0xFA, 0xF6,
    0xC9, 0xE5, 0x8F, 0x06, 0xA9, 0xB0, 0xE1, 0xEF,
    0x38, 0xA5, 0x73, 0x91, 0xA8, 0x35, 0xDD, 0x38,
    0xA8, 0x14, 0x1B, 0xD1, 0x7A, 0x5D, 0xBF, 0xA1,
    0xE4, 0x51, 0xD0, 0xBA, 0xAF, 0x66, 0x47, 0x1E,
    0x28, 0x46, 0xFB, 0xCB, 0x73, 0x07, 0xE7, 0xE7,
    0xFA, 0x59, 0x25, 0x26, 0x94, 0xC0, 0x50, 0x3A,
    0x54, 0x73, 0x72, 0x13, 0xF9, 0x0C, 0xF3, 0x1A,
    0xCB, 0x53, 0xE1, 0x77, 0xFA, 0x1D, 0x78, 0xCF
};

static UINT8 g_u8_edid_default[256] =
{
    0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
    0x34, 0x23, 0x01, 0x01, 0x01, 0x02, 0x03, 0x04,
    0x01, 0x18, 0x01, 0x03, 0x80, 0x33, 0x1D, 0x78,
    0xEF, 0xEE, 0x91, 0xA3, 0x54, 0x4C, 0x99, 0x26,
    0x0F, 0x50, 0x54, 0x2D, 0xCF, 0x00, 0x81, 0x00,
    0x81, 0xC0, 0x81, 0x80, 0xD1, 0xC0, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0xF3, 0x39,
    0x80, 0x18, 0x71, 0x38, 0x2D, 0x40, 0x58, 0x2C,
    0x45, 0x00, 0xC4, 0x8E, 0x21, 0x00, 0x00, 0x1E,
    0x01, 0x1D, 0x00, 0x72, 0x51, 0xD0, 0x1E, 0x20,
    0x6E, 0x28, 0x55, 0x00, 0xC4, 0x8E, 0x21, 0x00,
    0x00, 0x1E, 0x3D, 0x5B, 0x00, 0xFD, 0x00, 0x32,
    0x55, 0x1E, 0x51, 0x11, 0x00, 0x0A, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x3D, 0x5B, 0x00, 0xFC,
    0x00, 0x48, 0x44, 0x4D, 0x49, 0x20, 0x54, 0x4F,
    0x20, 0x41, 0x48, 0x44, 0x0A, 0x20, 0x01, 0x5D,
    0x02, 0x03, 0x1F, 0x41, 0x4C, 0x04, 0x1F, 0x02,
    0x10, 0x21, 0x11, 0x22, 0x20, 0x12, 0x13, 0x01,
    0x03, 0x23, 0x09, 0x07, 0x07, 0x83, 0x5B, 0x3D,
    0x5B, 0x65, 0x03, 0x0C, 0x00, 0x10, 0x00, 0x02,
    0x3A, 0x80, 0x18, 0x71, 0x38, 0x2D, 0x40, 0x58,
    0x2C, 0x45, 0x00, 0xDD, 0x0C, 0x11, 0x00, 0x00,
    0x1E, 0x01, 0x1D, 0x00, 0x72, 0x51, 0xD0, 0x1E,
    0x20, 0x6E, 0x28, 0x55, 0x00, 0x10, 0x09, 0xCB,
    0x73, 0x07, 0x1E, 0x8C, 0x0A, 0xD0, 0x8A, 0x20,
    0xE0, 0x2D, 0x10, 0x10, 0x3E, 0x96, 0x00, 0x10,
    0x09, 0xCB, 0x73, 0x07, 0x18, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D
};

static BOOL g_b_hdmi_valid = FALSE;
static BOOL g_b_rxphy_status = TRUE;
static BOOL g_b_input_valid = FALSE;
static UINT8 g_u8_rx_stable_timer_count = 0;
static UINT16 g_u16_tmds_clk = 0;
static VIDEOTIMING_T g_t_hdmirx_timing;
static HDMI_CONFIG_T g_t_hdmirx_infoframe;
static UINT8 g_u8_ms7200_i2c_addr = MS7200_BOARD_I2C_ADDR;

static int _abs_int(int i)
{
    return (i < 0) ? -i : i;
}

static BOOL _hdmi_config_equal(const HDMI_CONFIG_T *ptLeft, const HDMI_CONFIG_T *ptRight)
{
    const UINT8 *pu8Left = (const UINT8 *)ptLeft;
    const UINT8 *pu8Right = (const UINT8 *)ptRight;
    UINT8 u8Index;

    for (u8Index = 0; u8Index < sizeof(HDMI_CONFIG_T); u8Index++)
    {
        if (pu8Left[u8Index] != pu8Right[u8Index])
        {
            return FALSE;
        }
    }
    return TRUE;
}

static VOID _select_ms7200_i2c_addr(VOID)
{
    mculib_i2c_mux(0);
    if (mculib_i2c_check_ack(MS7200_BOARD_I2C_ADDR))
    {
        g_u8_ms7200_i2c_addr = MS7200_BOARD_I2C_ADDR;
    }
    else if (mculib_i2c_check_ack(MS7200_BOARD_I2C_ADDR_B2))
    {
        g_u8_ms7200_i2c_addr = MS7200_BOARD_I2C_ADDR_B2;
    }
    else
    {
        g_u8_ms7200_i2c_addr = MS7200_BOARD_I2C_ADDR;
    }
    HAL_SetChipAddr(g_u8_ms7200_i2c_addr);
}

VOID app_ms7200_adjust_output_phase(UINT16 u16Pixclk)
{
    mculib_i2c_mux(0);
    HAL_SetChipAddr(g_u8_ms7200_i2c_addr);
    ms7200_dvout_phase_adjust((u16Pixclk < 10000) ? FALSE : TRUE, 0);
}

static VOID _default_hdmi_video_config(VOID)
{
    g_t_hdmirx_infoframe.u8_vic = 0;
    g_t_hdmirx_infoframe.u8_clk_rpt = HDMI_X1CLK;
    g_t_hdmirx_infoframe.u8_scan_info = HDMI_OVERSCAN;
    g_t_hdmirx_infoframe.u8_aspect_ratio = HDMI_16X9;
    g_t_hdmirx_infoframe.u8_color_space = HDMI_RGB;
    g_t_hdmirx_infoframe.u8_color_depth = HDMI_COLOR_DEPTH_8BIT;
    g_t_hdmirx_infoframe.u8_colorimetry = HDMI_COLORIMETRY_709;
}

static VOID _default_hdmi_vendor_config(VOID)
{
    g_t_hdmirx_infoframe.u8_video_format = HDMI_NO_ADD_FORMAT;
    g_t_hdmirx_infoframe.u8_4Kx2K_vic = HDMI_4Kx2K_30HZ;
    g_t_hdmirx_infoframe.u8_3D_structure = HDMI_FRAME_PACKING;
}

static VOID _clear_input_status(VOID)
{
    g_b_input_valid = FALSE;
    g_b_hdmi_valid = FALSE;
    g_u8_rx_stable_timer_count = 0;
}

static VOID _config_dvout_for_board(VOID)
{
    ms7200_dvout_init(&g_t_dvout_config, FALSE);
}

VOID app_ms7200_init(VOID)
{
    mculib_i2c_mux(0);
    _select_ms7200_i2c_addr();
    (VOID)ms7200_chip_connect_detect(g_u8_ms7200_i2c_addr);
    HAL_SetChipAddr(g_u8_ms7200_i2c_addr);
    ms7200_hdmirx_init();
    ms7200_hdmirx_hdcp_init(g_u8_hdcp_ksv, g_u8_hdcp_key);
    _config_dvout_for_board();
    ms7200_hdmirx_hpd_config(FALSE, g_u8_edid_default);
    _clear_input_status();
}

BOOL app_ms7200_is_valid(VOID)
{
    return g_b_hdmi_valid;
}

BOOL app_ms7200_get_input_timing(VIDEOTIMING_T *ptTiming)
{
    if (!g_b_hdmi_valid || ptTiming == NULL)
    {
        return FALSE;
    }
    *ptTiming = g_t_hdmirx_timing;
    return TRUE;
}

BOOL app_ms7200_get_input_vic(UINT8 *pu8Vic)
{
    if (!g_b_hdmi_valid || pu8Vic == NULL)
    {
        return FALSE;
    }
    *pu8Vic = g_t_hdmirx_infoframe.u8_vic;
    return TRUE;
}

VOID app_ms7200_service(VOID)
{
    UINT8 u8_rxphy_status;
    UINT32 u32_int_status;
    BOOL b_source_connected;

    mculib_i2c_mux(0);
    HAL_SetChipAddr(g_u8_ms7200_i2c_addr);

    b_source_connected = ms7200_hdmirx_source_connect_detect();
    ms7200_hdmirx_hpd_config(b_source_connected, NULL);

    if (!b_source_connected)
    {
        ms7200_dvout_audio_config(FALSE);
        ms7200_dvout_video_config(FALSE);
        g_b_rxphy_status = FALSE;
        g_u16_tmds_clk = 0;
        _clear_input_status();
        return;
    }

    u32_int_status = ms7200_hdmirx_interrupt_get_and_clear(RX_INT_INDEX_HDMI,
        FREQ_LOCK_ISTS | FREQ_UNLOCK_ISTS | CLK_CHANGE_ISTS, TRUE);
    if (u32_int_status)
    {
        if (u32_int_status & CLK_CHANGE_ISTS)
        {
            if (_abs_int(ms7200_hdmirx_input_clk_get() - g_u16_tmds_clk) > 1000)
            {
                g_b_rxphy_status = FALSE;
            }
        }
        if ((u32_int_status & (FREQ_LOCK_ISTS | FREQ_UNLOCK_ISTS)) == FREQ_LOCK_ISTS)
        {
            g_b_rxphy_status = TRUE;
        }
        if (!g_b_rxphy_status)
        {
            ms7200_dvout_audio_config(FALSE);
            ms7200_dvout_video_config(FALSE);
            u8_rxphy_status = ms7200_hdmirx_rxphy_config(&g_u16_tmds_clk);
            g_b_rxphy_status = u8_rxphy_status ? (u8_rxphy_status & 0x01) : TRUE;
            _clear_input_status();
        }
    }

    if (!g_b_rxphy_status)
    {
        u8_rxphy_status = ms7200_hdmirx_rxphy_config(&g_u16_tmds_clk);
        g_b_rxphy_status = u8_rxphy_status ? (u8_rxphy_status & 0x01) : TRUE;
        _clear_input_status();
    }

    if (g_u16_tmds_clk < 500)
    {
        g_u16_tmds_clk = ms7200_hdmirx_input_clk_get();
        if (g_u16_tmds_clk < 500)
        {
            return;
        }
    }

    u32_int_status = ms7200_hdmirx_interrupt_get_and_clear(RX_INT_INDEX_MDT,
        MDT_STB_ISTS | MDT_USTB_ISTS, TRUE);
    if (u32_int_status)
    {
        if (!(g_b_input_valid && (u32_int_status == MDT_STB_ISTS)))
        {
            ms7200_dvout_audio_config(FALSE);
            ms7200_dvout_video_config(FALSE);
            ms7200_hdmirx_audio_config(FALSE, g_u16_tmds_clk);
            ms7200_hdmirx_core_reset(HDMI_RX_CTRL_PDEC | HDMI_RX_CTRL_AUD);
            ms7200_hdmirx_interrupt_get_and_clear(RX_INT_INDEX_PDEC, PDEC_ALL_ISTS, TRUE);
            _clear_input_status();
        }
    }

    if (!g_b_input_valid)
    {
        if (g_u8_rx_stable_timer_count < RX_STABLE_TIMEOUT)
        {
            g_u8_rx_stable_timer_count++;
            return;
        }

        g_b_input_valid = ms7200_hdmirx_input_timing_get(&g_t_hdmirx_timing);
        if (!g_b_input_valid)
        {
            _clear_input_status();
            return;
        }

        u32_int_status = ms7200_hdmirx_interrupt_get_and_clear(RX_INT_INDEX_PDEC, PDEC_ALL_ISTS, TRUE);
        ms7200_hdmirx_input_infoframe_get(&g_t_hdmirx_infoframe);
        g_t_hdmirx_infoframe.u16_video_clk = g_u16_tmds_clk;
        if (!(u32_int_status & AVI_RCV_ISTS))
        {
            _default_hdmi_video_config();
        }
        if (!(u32_int_status & AIF_RCV_ISTS))
        {
            _default_hdmi_vendor_config();
        }
        if (!(u32_int_status & VSI_RCV_ISTS))
        {
            _default_hdmi_vendor_config();
        }

        ms7200_hdmirx_video_config(&g_t_hdmirx_infoframe);
        ms7200_hdmirx_audio_config(FALSE, g_u16_tmds_clk);
        ms7200_dvout_video_config(TRUE);
        ms7200_dvout_audio_config(FALSE);

        g_b_hdmi_valid = TRUE;
        return;
    }

    u32_int_status = ms7200_hdmirx_interrupt_get_and_clear(RX_INT_INDEX_PDEC, PDEC_ALL_ISTS, TRUE);
    if (u32_int_status & (AVI_CKS_CHG_ISTS | AIF_CKS_CHG_ISTS | VSI_CKS_CHG_ISTS))
    {
        HDMI_CONFIG_T t_hdmi_infoframe;
        ms7200_hdmirx_input_infoframe_get(&t_hdmi_infoframe);
        t_hdmi_infoframe.u16_video_clk = g_u16_tmds_clk;
        if (!_hdmi_config_equal(&t_hdmi_infoframe, &g_t_hdmirx_infoframe))
        {
            ms7200_dvout_audio_config(FALSE);
            ms7200_dvout_video_config(FALSE);
            ms7200_hdmirx_video_config(&t_hdmi_infoframe);
            ms7200_hdmirx_audio_config(FALSE, g_u16_tmds_clk);
            ms7200_dvout_video_config(TRUE);
            ms7200_dvout_audio_config(FALSE);
            g_t_hdmirx_infoframe = t_hdmi_infoframe;
        }
    }
}
