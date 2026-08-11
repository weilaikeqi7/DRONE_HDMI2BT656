#include "app_oled.h"

#define OLED_I2C_MUX            1
#define OLED_I2C_ADDR_DEFAULT   0xA8
#define OLED_MTP_LOAD_DELAY_MS  120
#define OLED_VIDEO_SETTLE_MS    80

typedef struct
{
    UINT8 u8_reg;
    UINT8 u8_val;
} OLEDREG_T;

static const OLEDREG_T g_t_oled_common_prefix[] =
{
    {0xFA, 0x00}, /* Enable BT.656 and YCbCr processing. */
    {0xFB, 0x00}, /* Enable YCbCr processing. */
    {0x01, 0x00}, /* BT.656 input, internal test pattern disabled. */
    {0x05, 0x04}, /* Embedded sync, interlaced scan. */
    {0x06, 0x26}, /* Convert the 8-bit BT.656 stream internally. */
};

/* IR core: PSQ26 768x576i, 1888 BT.656 bytes/line, 29.5 MHz. */
static const OLEDREG_T g_t_oled_768x576i_timing[] =
{
    {0x0C, 0x01}, /* IR: enable odd/even-field decoding. */
    {0x0E, 0xB0}, /* H total = 1888 / 2 = 944 = 0x3B0 pixels. */
    {0x0F, 0x03},
    {0x11, 0x00}, /* H active = 0x300 = 768 pixels. */
    {0x12, 0x03},
    {0x14, 0x20}, /* V active = 0x120 = 288 lines per field. */
    {0x15, 0x01},
    {0x18, 0x38}, /* V total = 0x138 = 312 lines per field. */
    {0x19, 0x01},
};

/* HDMI diagnostic: standard 720x576i with field distinction disabled. */
static const OLEDREG_T g_t_oled_720x576i_timing[] =
{
    {0x0C, 0x01}, /* Interlaced input: enable odd/even-field decoding. */
    {0x0E, 0x60}, /* H total = 0x360 = 864 pixels. */
    {0x0F, 0x03},
    {0x11, 0xD0}, /* H active = 0x2D0 = 720 pixels. */
    {0x12, 0x02},
    {0x14, 0x20}, /* V active = 0x120 = 288 lines per field. */
    {0x15, 0x01},
    {0x18, 0x38}, /* V total = 0x138 = 312 lines per field. */
    {0x19, 0x01},
};

static const OLEDREG_T g_t_oled_common_suffix[] =
{
    {0x1F, 0x0A}, /* Full-screen stretch top margin. */
    {0x20, 0x0A}, /* Full-screen stretch bottom margin. */
    {0x21, 0x0A}, /* Full-screen stretch left margin. */
    {0x22, 0x0A},
    {0x92, 0x27}, /* YCbCr-to-RGB formula 1, FRC disabled. */
    {0x9E, 0x30}, /* BT.656 full-screen stretch path. */
    {0xA0, 0x08}, /* Enable image stretch. */
    {0xA7, 0xB5}, /* BT.656 stretch control. */
    {0x9C, 0xE0}, /* V2.1 PWM brightness: about 225 cd/m2. */
    {0xDB, 0x0F}, /* V2.1 BT.656 interlaced VPG/PWM scan mode. */
    {0xEA, 0xD0}, /* BT.656 8-bit input data mode. */
    {0xF5, 0xE7}, /* BT.656 stretch ratio from datasheet table 20. */
};

static UINT8 g_u8_oled_i2c_addr = OLED_I2C_ADDR_DEFAULT;

static VOID _oled_write_reg(UINT8 u8_addr, UINT8 u8_reg, UINT8 u8_val)
{
    UINT8 au8_addr[2];
    MS_I2CX_RW_REGISTER_T t_i2c;

    au8_addr[0] = u8_addr;
    au8_addr[1] = u8_reg;

    t_i2c.p_u8_addr_buffer = au8_addr;
    t_i2c.u8_addr_num = 2;
    t_i2c.p_u8_i2c_write_buffer = &u8_val;
    t_i2c.u16_i2c_write_bytes_num = 1;
    t_i2c.p_u8_i2c_read_buffer = NULL;
    t_i2c.u16_i2c_read_bytes_num = 0;
    mculib_i2c_rw_register(&t_i2c);
}

static VOID _oled_select_i2c_addr(VOID)
{
    if (mculib_i2c_check_ack(0xA8))
    {
        g_u8_oled_i2c_addr = 0xA8;
    }
    else if (mculib_i2c_check_ack(0xAA))
    {
        g_u8_oled_i2c_addr = 0xAA;
    }
    else
    {
        g_u8_oled_i2c_addr = OLED_I2C_ADDR_DEFAULT;
    }
}

static VOID _oled_write_table(const OLEDREG_T *ptTable, UINT8 u8Count)
{
    UINT8 i;

    for (i = 0; i < u8Count; i++)
    {
        _oled_write_reg(g_u8_oled_i2c_addr,
                        ptTable[i].u8_reg,
                        ptTable[i].u8_val);
    }
}

VOID app_oled_init(OLED_INPUT_MODE_T eMode)
{
    UINT8 u8_old_mux = mculib_i2c_get_mux();

    mculib_oled_reset();
    mculib_delay_ms(OLED_MTP_LOAD_DELAY_MS);
    mculib_i2c_mux(OLED_I2C_MUX);
    mculib_i2c_set_speed(I2C_SPEED_100K);

    _oled_select_i2c_addr();
    _oled_write_reg(g_u8_oled_i2c_addr, 0xAF, 0x01);
    _oled_write_table(g_t_oled_common_prefix,
                      sizeof(g_t_oled_common_prefix) / sizeof(g_t_oled_common_prefix[0]));
    if (eMode == OLED_INPUT_720X576I)
    {
        _oled_write_table(g_t_oled_720x576i_timing,
                          sizeof(g_t_oled_720x576i_timing) / sizeof(g_t_oled_720x576i_timing[0]));
    }
    else
    {
        _oled_write_table(g_t_oled_768x576i_timing,
                          sizeof(g_t_oled_768x576i_timing) / sizeof(g_t_oled_768x576i_timing[0]));
    }
    _oled_write_table(g_t_oled_common_suffix,
                      sizeof(g_t_oled_common_suffix) / sizeof(g_t_oled_common_suffix[0]));
    /* V2.1 power-on sequence: wait for at least one valid video frame,
     * then prepare the panel before enabling VCOM. */
    mculib_delay_ms(OLED_VIDEO_SETTLE_MS);
    _oled_write_reg(g_u8_oled_i2c_addr, 0xAF, 0x09);

    mculib_i2c_mux(u8_old_mux);
}

VOID app_oled_sleep(VOID)
{
    UINT8 u8_old_mux = mculib_i2c_get_mux();

    mculib_i2c_mux(OLED_I2C_MUX);
    mculib_i2c_set_speed(I2C_SPEED_100K);
    _oled_select_i2c_addr();

    _oled_write_reg(g_u8_oled_i2c_addr, 0xAF, 0x01);
    _oled_write_reg(g_u8_oled_i2c_addr, 0x92, 0xA3);

    mculib_i2c_mux(u8_old_mux);
}
