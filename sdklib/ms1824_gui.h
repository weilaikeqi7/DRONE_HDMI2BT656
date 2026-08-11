/**
******************************************************************************
* @file    ms1824_gui.c
* @author  
* @version V1.0.0
* @date    27-Dec-2018
* @brief   ms1824 OSD GUI Library interfaces interfaces declare
* @history    
*
* Copyright (c) 2009-2014, MacroSilicon Technology Co.,Ltd.
******************************************************************************/
#ifndef _MACROSILICON_MS1824_GUI_H_
#define _MACROSILICON_MS1824_GUI_H_

#include "ms1824_comm.h"

typedef struct _OSD_INFORMATION_
{
    UINT8 u8_fontWidth;       //osd font width
    UINT8 u8_fontHeight;      //osd font height

    UINT16 u16_1bppNum;       //osd 1bpp font num
    UINT8 u8_2bppNum;         //osd 2bpp font num
    UINT8 u8_4bppNum;         //osd 4bpp font num

    UINT8 u8_colorTable_size; //osd color table size
    UINT8 *p_u8_colorTable;   //osd color table data

    UINT8 *p_u8_1bppData;     //osd 1bpp font table data
    UINT8 *p_u8_2bppData;     //osd 2bpp font table data
    UINT8 *p_u8_4bppData;     //osd 4bpp font table data
}MS1824_OSDINFO_T;

typedef enum _OSD_WINSEL_
{
    OSD_DISPLAYWIN     = 0,   //osd display window
    OSD_HIGHLIGHTWIN1  = 1,   //osd highlight window1
    OSD_HIGHLIGHTWIN2  = 2,   //osd highlight window2
    OSD_HIGHLIGHTWIN3  = 3    //osd highlight window3
}MS1824_OSDWINSEL_E;

typedef struct _OSD_SETRECT_
{
    UINT16 u16_x; //rect horizontal direction start positon, uint pixel
    UINT16 u16_y; //rect vertical direction start positon, uint line
    UINT16 u16_w; //rect horizontal direction size
    UINT16 u16_h; //rect vertical direction size
}MS1824_OSDRECT_T;

typedef struct _OSD_SETCOLOR_
{
    UINT8 u8_R;
    UINT8 u8_G;
    UINT8 u8_B;  
}OSDSETCOLOR_T;

typedef enum _OSD_WINROTATE_
{
    OSD_ROTATE0    = 0, //normal, no rotate
    OSD_ROTATE90   = 1, //rotate 90 degrees
    OSD_ROTATE180  = 2, //rotate 180 degrees
    OSD_ROTATE270  = 3  //rotate 270 degrees
}OSD_ROTATE_E;

typedef enum _OSD_FILLCOLORTYPE_
{
    OSD_FILLCOLOR_0 = 0, //fill in pure color
    OSD_FILLCOLOR_1 = 1, //fill in gradient color, gradual change from left to right
    OSD_FILLCOLOR_2 = 2, //fill in gradient color, gradual change from top to bottom
    OSD_FILLCOLOR_3 = 3, //fill in gradient color, gradual change from left/right to middle
    OSD_FILLCOLOR_4 = 4  //fill in gradient color, gradual change from top/bottom to middle
}OSD_FILLCOLORTYPE_E;

typedef enum _OSD_FONTPATTERNCOLOR_
{
    OSD_PATTERNCOLOR0   = 0, // osd color table group0 color
    OSD_PATTERNCOLOR1   = 1, // osd color table group1 color
    OSD_PATTERNCOLOR2   = 2, // osd color table group2 color
    OSD_PATTERNCOLOR3   = 3  // osd color table group3 color
}OSD_FONTPATTERNCOLOR_E;

typedef struct _OSD_WIN_ATTR_
{
    UINT8         u8_bd_en;          //osd window border enable
    UINT8         u8_bd_width;       //osd window border width, range from 0~7
    OSDSETCOLOR_T st_bd_color;       //osd window border color   RGB color data
    //
    UINT8         u8_rounded_en;     //osd window rounded corner enable
    UINT8         u8_rounded_radius; //osd window rounded corner radius, range from 0~15
    //
    UINT8         u8_fill_color_en;  //osd window fill color enable
    UINT8         u8_fill_color_type;//osd window fill color type  enum to OSD_FILLCOLORTYPE_E
    OSDSETCOLOR_T u8_fill_color_0;   //color0 for pure color    RGB color data
    OSDSETCOLOR_T u8_fill_color_1;   //color0 and color1 for gradient color    RGB color data
    //
    UINT8         u8_rotate_degrees; //osd window rotate degrees  enum to OSD_ROTATE_E
    //
    UINT8         u8_attr_rp_en;     //osd font attribute replace enable, only effect to highlight window
    UINT8         u8_attr_rp_val;    //osd replace font attribute   enum to OSD_FONTPATTERNCOLOR_E
}MS1824_OSDWINATTR_T;

typedef struct _OSD_FONT_HIGHLIGHT_
{
    UINT8          u8_highlight_mode;   //osd font hihlight mode  0:background  1:foreground
    UINT8          u8_highlight_line;  //osd font highlight line number
    OSDSETCOLOR_T *pst_highlight_color;//osd font highlight color(RGB)
}MS1824_OSD_FONTHL_T;



/**********************************************************************************************
*  Function name:   ms1824_osd_init
*  Description:     osd init set font size font num color table and font data
*  Entry:           [in] MS1824_OSDINFO_T
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_init(MS1824_OSDINFO_T *pst_osdInfo);

/**********************************************************************************************
*  Function name:   ms1824_osd_trigger
*  Description:     osd trigger
*  Entry:           [in] VOID
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_trigger(VOID);

/**********************************************************************************************
*  Function name:   ms1824_osd_window_show
*  Description:     show osd window
*  Entry:           [in]VOID
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_window_show(VOID);

/**********************************************************************************************
*  Function name:   ms1824_osd_window_hide
*  Description:     hide osd window
*  Entry:           [in]VOID
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_window_hide(VOID);

/**********************************************************************************************
*  Function name:   ms1824_osd_enable
*  Description:     osd display window enable
*  Entry:           [in] UINT8 u8_win_sel: display window or highlight window1~3
*                        BOOL b_enable:    1:enable  0:disable
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_win_enable(UINT8 u8_win_sel, BOOL b_enable);

/**********************************************************************************************
*  Function name:   ms1824_osd_win_attr
*  Description:     select osd window and set osd window attribute
*  Entry:           [in] UINT8 u8_win_sel: display window or highlight window1~3
*                        MS1824_OSDWINATTR_T pst_win_attr
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_win_attr(UINT8 u8_win_sel, MS1824_OSDWINATTR_T *pst_win_attr);

/**********************************************************************************************
*  Function name:   ms1824_osd_set_window
*  Description:     select osd window and set osd window size position
*  Entry:           [in] UINT8 u8_win_sel:  display window or highlight window1~3
*                        MS1824_OSDRECT_T pst_rect
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_set_window(UINT8 u8_win_sel, MS1824_OSDRECT_T *pst_rect);

/**********************************************************************************************
*  Function name:   ms1824_osd_font_highlight
*  Description:     set osd font highlight
*  Entry:           [in] MS1824_OSD_FONTHL_T
*                        b_highlight_mode     0:background   1:foreground
*                        u8_highlight_line    base 0
*                        st_highlight_color
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_font_highlight(MS1824_OSD_FONTHL_T *pst_hl);

/**********************************************************************************************
*  Function name:   ms1824_osd_font_highlight_en
*  Description:     set osd highlight enable
*  Entry:           [in] BOOL b_enable   1:enable  0:disable
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_font_highlight_en(BOOL b_enable);

/**********************************************************************************************
*  Function name:   ms1824_osd_colorkey
*  Description:     set osd color key
*  Entry:           [in] BOOL b_enable   1:enable  0:disable
*                        UINT32 UINT8 u8_colorkey_sel  1:color key1   2:color key2
*                        u32_val   color key (RGB color space)
*                        UINT8 u8_alf_ratio
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_colorkey(UINT8 u8_colorkey_sel, UINT32 u32_val, UINT8 u8_alf_ratio, BOOL b_enable);

/**********************************************************************************************
*  Function name:   ms1824_osd_trans_font
*  Description:     set osd window transparency 
*  Entry:           [in] BOOL b_enable   1:enable  0:disable
*                        UINT8 u8_trans  0:background  1:foreground  (transparency mode select)
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_trans_font(UINT8 u8_trans, BOOL b_enable);

/**********************************************************************************************
*  Function name:   ms1824_osd_alf_target_ratio
*  Description:     set osd window alpha ration and step 
*  Entry:           [in] UINT8 u8_target_ratio   osd window target alf ratio(255 mixed output is all osd data)
*                        UINT8 u8_step   set osd window every frame changes
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_alf_target_ratio(UINT8 u8_target_ratio, UINT8 u8_step);

/**********************************************************************************************
*  Function name:   ms1824_osd_font_colortable
*  Description:     select font color table 
*  Entry:           [in] UINT8 u8_color_table: select show font color table before show font function
*                   OSD_FONTPATTERNCOLOR_E
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_font_colortable(UINT8 u8_color_table);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_fonts
*  Description:     show osd font 
*  Entry:           [in]UINT8 u8_x:      h position(base display window)
*                       UINT8 u8_y:      v position(base display window)
*                       UINT16 u16_len:  show font length
*                       UINT16 u16_idx:  font index based on font table
*
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_fonts(UINT8 u8_x, UINT8 u8_y, UINT16 u16_len, UINT16 *u16_idx);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_char
*  Description:     show char
*  Entry:           [in]UINT8 u8_x:      h position(base display window)
*                       UINT8 u8_y:      v position(base display window)
*                       CHAR  ch:        charater(ASCII)
*
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_char(UINT8 u8_x, UINT8 u8_y, CHAR ch);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_string
*  Description:     show string
*  Entry:           [in]UINT8 u8_x:      h position(base display window)
*                       UINT8 u8_y:      v position(base display window)
*                       CHAR  *pstr:     charater string(ASCII)
*
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_string(UINT8 u8_x, UINT8 u8_y, CHAR *pstr);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_length_string
*  Description:     show string
*  Entry:           [in]UINT8 u8_x:      h position(base display window)
*                       UINT8 u8_y:      v position(base display window)
*                       UINT8 u8_len:    show string length(how many fonts do you want to display)
*                       CHAR  *pstr:     charater string(ASCII)
*
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_length_string(UINT8 u8_x, UINT8 u8_y, UINT8 u8_len, CHAR *pstr);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_icon
*  Description:     show font icon in display window
*  Entry:           [in]UINT8 u8_x:         h position(base display window)
*                       UINT8 u8_y:         v position(base display window)
*                       UINT16 u16_idx:     font icon start index
*                       UINT8 u8_icon_size: font icon size(u8_icon_size[7:4]:icon width  u8_icon_size[3:0]:icon height)
*                       Example:u8_icon_size = 0x34   the font icon width is 3 height is 4
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_icon(UINT8 u8_x, UINT8 u8_y, UINT16 u16_idx, UINT8 u8_icon_size);

/**********************************************************************************************
*  Function name:   ms1824_osd_font_scale
*  Description:     show string
*  Entry:           [in]UINT16 u16_h_ratio:      h scaler coefficient 100 1X   200 2X  400 4X
*                       UINT16 u16_v_ratio:      v scaler coefficient 100 1X   200 2X  400 4X
*
*  Returned value:  None
*  Remark:
**********************************************************************************************/
VOID ms1824_osd_font_scale(UINT16 u16_h_ratio, UINT16 u16_v_ratio);

/**********************************************************************************************
*  Function name:   ms1824_osd_show_number
*  Description:     Used to display decimal values
*  Entry:           [in]UINT8 u8_x:      h position(base display window)
*                       UINT8 u8_y:      v position(base display window)
*                       UINT8 u8_Value:  show dec number(0x10 -> 16)
*
*  Returned value:  None
*  Remark: need to trigger when using
**********************************************************************************************/
VOID ms1824_osd_show_number(UINT8 u8_x, UINT8 u8_y, UINT8 u8_Value);


// set window size
#define ms1824_osd_display_win_size(rect)     ms1824_osd_set_window(OSD_DISPLAY_WIN, rect)
#define ms1824_osd_hl_win1_size(rect)         ms1824_osd_set_window(OSD_HIGHLIGHT_WIN1, rect)
#define ms1824_osd_hl_win2_size(rect)         ms1824_osd_set_window(OSD_HIGHLIGHT_WIN2, rect)
#define ms1824_osd_hl_win3_size(rect)         ms1824_osd_set_window(OSD_HIGHLIGHT_WIN3, rect)
// set window attribute
#define ms1824_osd_display_win_attr(attr)     ms1824_osd_win_attr(OSD_DISPLAY_WIN, attr)
#define ms1824_osd_hl_win1_attr(attr)         ms1824_osd_win_attr(OSD_HIGHLIGHT_WIN1, attr)
#define ms1824_osd_hl_win2_attr(attr)         ms1824_osd_win_attr(OSD_HIGHLIGHT_WIN2, attr)
#define ms1824_osd_hl_win3_attr(attr)         ms1824_osd_win_attr(OSD_HIGHLIGHT_WIN3, attr)
// set window enable or disable
#define ms1824_osd_display_win_enable(en)     ms1824_osd_win_enable(OSD_DISPLAY_WIN, en)
#define ms1824_osd_hl_win1_enable(en)         ms1824_osd_win_enable(OSD_HIGHLIGHT_WIN1, en)
#define ms1824_osd_hl_win2_enable(en)         ms1824_osd_win_enable(OSD_HIGHLIGHT_WIN2, en)
#define ms1824_osd_hl_win3_enable(en)         ms1824_osd_win_enable(OSD_HIGHLIGHT_WIN3, en)


#endif //_MACROSILICON_MS1824_GUI_H_
