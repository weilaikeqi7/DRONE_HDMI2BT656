/**
******************************************************************************
* @file    ms1824_.h
* @author  
* @version V1.0.0
* @date    3-Sep-2018
* @brief   header file of ms1824 sdk interface
* @history    
*
* Copyright (c) 2009-, MacroSilicon Technology Co.,Ltd.
******************************************************************************/

#ifndef __MACROSILICON_MS1824__H__
#define __MACROSILICON_MS1824__H__


#include "ms1824_comm.h"
#include "ms1824_timing_table.h"

typedef enum __MS1824_ERRCODE__
{
    MS1824ERR_OK       = 0,
    MS1824ERR_PARA     = 1,
    MS1824ERR_MEMI     = 2
}MS1824ERR_E;

typedef enum __MS1824_VIDEOPATH__
{
    MS1824_VIDEO1      = 0,
    MS1824_VIDEO2      = 1
}MS1824VPATH_E;

typedef struct __MS1824_INIT__
{
    UINT32     u32fosc;      // unit is Hz
    UINT32     u32memdesity; // unit is Byte
    UINT32     u32memclock;  // unit is Hz
}MS1824INI_T;

typedef enum __MS1824_IDTYPE__
{
    MS1824ID_B2      = 0,
    MS1824ID_BA      = 1,
    MS1824ID_B2BA    = 2,
    MS1824ID_INVALID = 0xff
}MS1824ID_E;

typedef enum __MS1824_PORT__
{
    MS1824VP_CVBS            = 0,
    MS1824VP_SVIDEO          = 1,
    MS1824VP_VGA             = 2,
    MS1824VP_YPbPr           = 3,
    MS1824VP_RGBS            = 4,
    MS1824VP_DV              = 5,
    MS1824VP_VGA_FIX     = 6,  // vga input but without BDT
    MS1824VP_NONE            = 0xff

}MS1824VIDEO_PORT_E;

typedef enum MS1824_DATARATE_E
{
    MS1824_SDR             = 0,
    MS1824_DDR             = 1
}MS1824_DATARATE_E;

typedef enum __MS1824_DECHANNEL__
{
    MS1824_DE0             = 0,
    MS1824_DE1             = 1,
    MS1824_DENONE          = 0xff
}MS1824_DECHANNEL_E;

typedef enum __MS1824_CLKCHANNEL__
{
    MS1824_CLKI            = 0,
    MS1824_CLKO            = 1,
    MS1824_CLKNONE         = 0xff
}MS1824_CLKCHANNEL_E;

typedef enum __MS1824_SYNCCHANNEL__
{
    MS1824_SYNC0           = 0,
    MS1824_SYNC1           = 1,
    MS1824_SYNC2           = 2
}MS1824_SYNCCHANNEL_E; 

typedef enum __MS1824_SOGCHANNEL__
{
    MS1824_SOG0           = 0,
    MS1824_SOG1           = 1,
    MS1824_SOG2           = 2
}MS1824_SOGCHANNEL_E; 

typedef enum __MS1824_BITDEPTH__
{
    MS1824_8BITS           = 0,
    MS1824_16BITS          = 1,
    MS1824_24BITS          = 2
}MS1824_BITDEPTH_E;

typedef enum __MS1824_ADCCHANNEL__
{
    MS1824_ADCCHANNEL0       = 0,
    MS1824_ADCCHANNEL1       = 1,
    MS1824_ADCCHANNEL2       = 2,
    MS1824_ADCCHANNELSEC     = 3
}MS1824_ADCCHANNEL_E;

typedef enum _MS1824_DATA_CHMUX_
{
    MS1824_CVBS      = 0,   // incase digital it is YUV
    MS1824_SVIDEO_Y  = 1,   // incase digital it is Y
    MS1824_SVIDEO_C  = 2,   // incase digital it is C
    MS1824_VR        = 3, 
    MS1824_YG        = 4,
    MS1824_UB        = 5,
    MS1824_TST       = 6,
    MS1824_NONE      = 7
}MS1824_DATA_CHMUX_E;

typedef struct __MS1824_ANALOGVP_CONFIG__
{
    UINT8     u8ADCMux;     // MS1824_ADCCHANNEL_E only set when input
    UINT8     u8SyncChannel; //  in case RGBHV MS1824_SYNCCHANNEL_E
                             // in case SOG, it is SOG channel  (MS1824_SOGCHANNEL_E)
    UINT8     u8_vrChannel; // use MS1824_ANALOG_CHMUX_E to define VR channel 
    UINT8     u8_ygChannel; // use MS1824_ANALOG_CHMUX_E to define YG channel 
    UINT8     u8_ubChannel; // use MS1824_ANALOG_CHMUX_E to define UB channel 
}MS1824ANALOGPORTCFG_T;

typedef enum _E_MS1824_DV_CSC_TYPE_
{
    MS1824_RGB           = 0,
    MS1824_YUV601        = 1,
    MS1824_YUV709        = 2
}MS1824_DVCSCTYPE_E;

/* itu type */
typedef enum _E_MS1824_DV_ITU_TYPE_
{
    MS1824_NO_EMBEDDED   = 0,
    MS1824_BT656         = 1,
    MS1824_BT1120        = 2,
    MS1824_HSVS          = 3,
    MS1824_HSVSDE        = 4,
    MS1824_VSDE          = 5
}MS1824_DVITUTYPE_E;

typedef enum _E_MS1824DVIN_SYNC_SWAP_
{
    MS1824_SYNCSWAP_DEHSVS    = ((UINT8)0x00), // de - de hs - hs vs - vs
    MS1824_SYNCSWAP_DEVSHS    = ((UINT8)0x01), // de - de hs - vs vs - hs
    MS1824_SYNCSWAP_HSDEVS    = ((UINT8)0x02), // de - hs hs - de vs - vs
    MS1824_SYNCSWAP_HSVSDE    = ((UINT8)0x03), // de - hs hs - vs vs - de
    MS1824_SYNCSWAP_VSHSDE    = ((UINT8)0x04), // de - vs hs - hs vs - de
    MS1824_SYNCSWAP_VSDHSE    = ((UINT8)0x05)  // de - vs hs - de vs - hs
}MS1824DVINSYNSWAP_E;

typedef enum _E_MS1824_DV_SYNCFLIP_
{
    MS1824_HSYNCFLIP     = 1,
    MS1824_VSYNCFLIP     = 2,
    MS1824_DEFLIP        = 4,
    MS1824_CLKFLIP       = 8,
    MS1824_UVLFIP        = 16,
    MS1824_YCLFIP        = 32,
    MS1824_BITFLIP       = 64
    
}MS1824_SYNCFLIP_E;

typedef struct __MS1824_DIGITALVP_CONFIG__
{
    UINT8     u8flag;
    UINT8     u8DEChannel; // MS1824_DECHANNEL_E
    UINT8     u8CLKChannel; // MS1824_CLKCHANNEL_E
    UINT8     u8SyncChannel; // MS1824_SYNCCHANNEL_E
    UINT8     u8BitDepth; // MS1824_BITDEPTH_E
    UINT8     u8StartPin; // DIO data start from pin index 0 -24
    UINT8     u8DataRate; // MS1824_DATARATE_E
    UINT8     u8ClrSpace; // MS1824_DVCSCTYPE_E
    UINT8     u8ITU;      // MS1824_DVITUTYPE_E
    UINT8     u8Phase;    // for digital in, range: 0-31
    UINT8     u8BITS07;      // LSB0-7 MS1824_DATA_CHMUX_E
    UINT8     u8BITS815; // bits8-15 MS1824_DATA_CHMUX_E to 
    UINT8     u8BITS1624; // MSB16-24 MS1824_DATA_CHMUX_E
    UINT8     u8SyncSwap; // MS1824DVINSYNSWAP_E
}MS1824DIGITALPORTCFG_T;

typedef struct __MS1824_VIDEOPORT_CONFIG__
{
    UINT8     u8Port; // VIO_PORT_E
    VOID*     pVPCfg; // in case video port is analog , point to MS1824ANALOGPORTCFG_T
                      // in case video port is digital , point to MS1824DIGITALPORTCFG_T
}MS1824VIDEOPORTCFG_T;

typedef struct __MS1824_VIDEOOUTTIMING_CONFIG__
{
    UINT8     u8Port; // VIO_PORT_E
    UINT8     u8vic; // cvbs & sv out refer to MS1824_AVVIDEOFORMAT_E
                     // else MS1824_VIDEOFORMAT_E
    VOID*     pVPCfg; // in case video port is analog , should be NULL
                      // in case video port is digital , point to MS1824DIGITALPORTCFG_T
    VIDEOTIMING_T* ptTiming;
}MS1824VIDEOOUTTIMCFG_T;

typedef struct __MS1824_VDS__
{
    INT8       i8brightness; // brightness
    UINT8      u8contrast; // contrast    
    UINT8      u8saturation; // saturation
    UINT8      u8hues;
}MS1824BCSH_T;

typedef enum
{
    MS1824_PATTERN_PURE_BLACK           = ((UINT8)0x00),                       
    MS1824_PATTERN_PURE_BLUE            = ((UINT8)0x01),  
    MS1824_PATTERN_PURE_GREEN           = ((UINT8)0x02),  
    MS1824_PATTERN_PURE_RED             = ((UINT8)0x03),  
    MS1824_PATTERN_PURE_WHITE           = ((UINT8)0x04),  
    MS1824_PATTERN_CROSS_HATCH          = ((UINT8)0x05),  
    MS1824_PATTERN_HOR_RAMP             = ((UINT8)0x06),  
    MS1824_PATTERN_VER_RAMP             = ((UINT8)0x07),  
    MS1824_PATTERN_COLOR_BAR            = ((UINT8)0x08),  
    MS1824_PATTERN_HOR_GRAY_SACLE       = ((UINT8)0x09),  
    MS1824_PATTERN_VER_GRAY_SACLE       = ((UINT8)0x0A),  
    MS1824_PATTERN_2ND_HOR_GRAY_SACLE   = ((UINT8)0x0B),  
    MS1824_PATTERN_PRIMARY_COLOR        = ((UINT8)0x0C),  
    MS1824_PATTERN_INTERLACE_BLACK      = ((UINT8)0x0D),  
    MS1824_PATTERN_INTERLACE_RED        = ((UINT8)0x0E),  
    MS1824_PATTERN_INTERLACE_GREEN      = ((UINT8)0x0F),  
    MS1824_PATTERN_INTERLACE_BLUE       = ((UINT8)0x10)
}MS1824_PATTERN_E;

typedef enum _E_MS1824_TVD_DECODE_MODE_
{
    MS1824_TVD_2D_DECODE     = 0,
    MS1824_TVD_3D_DECODE
}MS1824DECODEMODE_E;

typedef struct _T_MS1824_VIDEO_SCALER_
{
    VIDEOSIZE_T tInSize;
    VIDEOSIZE_T tOutSize;
    VIDEOSIZE_T tMemSize;
}MS1824SCALER_T;

typedef struct _T_MS1824_RGB_ADJ_
{
    UINT8   u8RGain; /*range: 0 - 255*/
    UINT8   u8GGain; /*range: 0 - 255*/
    UINT8   u8BGain; /*range: 0 - 255*/
    INT16    i16ROfst; /*range: -512 - 511*/
    INT16    i16GOfst; /*range: -512 - 511*/
    INT16    i16BOfst; /*range: -512 - 511*/
}MS1824RGBADJ_T;


#ifdef __cplusplus
extern "C" {
#endif

/***************************************************************
*  Function name: ms1824_check_existed
*  Description:   check MS1824 chip is valid or not
*  Input parameters: None
*                    
*  Output parameters:  None
*  Returned value: return chip id (refer to MS1824ID_E)
***************************************************************/
MS1824_API UINT8 ms1824_check_existed(VOID);

/***************************************************************
*  Function name: ms1824_switch_id
*  Description:   switch MS1824 chip by different i2c slave ID
*  Input parameters: u8_id (slave ID for switched to B2 or BA)
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_switch_id(UINT8 u8_id);

/***************************************************************
*  Function name: ms1824_set_parameters
*  Description:  set MS1824 chip with specific parameters
*  Input parameters: pInit (refer to MS1824INI_T)
*           Note if parameters is default value then no need to call this API
*           Default value: FOSC = 27MHz, MEMCLK = 135MHz, MEM DENSITY = 8MBytes 
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_parameters(MS1824INI_T* pInit);

/***************************************************************
*  Function name: ms1824_set_user_timing_table
*  Description:  set MS1824 sdk related timing table defined by user
*  Input parameters: ptTimingTable (refer to MISCTIMING_T)
*                             u8size (timing table size)
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_user_timing_table(MISCTIMING_T* ptTimingTable, UINT8 u8size);

/***************************************************************
*  Function name: ms1824_uninit
*  Description:   set MS1824 chip to uninitlize mode (power off & reset mode)
*  Input parameters: None
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_uninit(VOID);

/***************************************************************
*  Function name: ms1824_init
*  Description:   init ms1824 (only sdram controller is initialized)
*  Input parameters: UINT8, 0 - no cvbs & svideo input
*                           1 - support cvbs&svideo input
*                    
*  Output parameters:  None
*  Returned value: UINT8, refer to MS1824ERR_E
***************************************************************/
MS1824_API UINT8 ms1824_init(UINT8 u8flag, UINT8 u8_pa);

/***************************************************************
*  Function name: ms1824_config_input_video1_port
*  Description:   configure input video path1 port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                             video 1 support all kinds of input port  type but does not support MS1824_ADCCHANNELSEC
*                    UINT8 u8_pa, if the value of u8_pa is oxff, it is invalid
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_input_video1_port(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_cvbs_input_video
*  Description:   configure cvbs input video port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                             must be path video 1
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_cvbs_input_video(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_svideo_input_video
*  Description:   configure svideo input video port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                             must be path video 1
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_svideo_input_video(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_vga_input_video
*  Description:   configure vga input video port
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                    u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_vga_input_video(UINT8 u8Path, MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_compsitesync_input_video
*  Description:   configure ypbpr or rgbs input video port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                    u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_compsitesync_input_video(UINT8 u8Path, MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_dv_input_video
*  Description:   configure dv input video port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                    u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_dv_input_video(UINT8 u8Path, MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_input_video2_port
*  Description:   configure input video path2 port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*                             video 2 support MS1824VP_VGA \ MS1824VP_YPbPr \ MS1824VP_DV
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_input_video2_port(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_shutdowm_video_port
*  Description:   shut down video input port  
*  Input parameters:  u8Path refer to MS1824VPATH_E
*                     ptVideo refer to MS1824VIDEOPORTCFG_T
*                             video 2 support MS1824VP_VGA \ MS1824VP_YPbPr \ MS1824VP_DV
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/

MS1824_API VOID ms1824_shutdown_video_port(UINT8 u8Path, MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_output_video_port
*  Description:   configure video output port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_output_video_port(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_dual_output_video_port
*  Description:   configure video output port (analog and digital)
*  Input parameters: ptAnalog refer to MS1824VIDEOPORTCFG_T
*                    ptDigital refer to MS1824DIGITALPORTCFG_T
*
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_dual_output_video_port(MS1824VIDEOPORTCFG_T *ptAnalog, MS1824DIGITALPORTCFG_T *ptDigital);


/***************************************************************
*  Function name: ms1824_config_analog_output_video_port
*  Description:   configure analog video output port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_analog_output_video_port(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_config_digital_output_video_port
*  Description:   configure digital video output port 
*  Input parameters: ptVideo refer to MS1824VIDEOPORTCFG_T
*
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_config_digital_output_video_port(MS1824VIDEOPORTCFG_T *ptVideo);

/***************************************************************
*  Function name: ms1824_bcsh
*  Description:   configure video output bcsh 
*  Input parameters: ptBCSH refer to MS1824BCSH_T, u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_bcsh(UINT8 u8Path, MS1824BCSH_T *ptBCSH);

/***************************************************************
*  Function name: ms1824_pattern_on
*  Description:   turn on video path pattern with specific type 
*  Input parameters: u8Type refer to MS1824_PATTERN_E, u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_pattern_on(UINT8 u8Path, UINT8 u8Type);

/***************************************************************
*  Function name: ms1824_pattern_off
*  Description:   turn off video path pattern
*  Input parameters: u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_pattern_off(UINT8 u8Path);

/***************************************************************
*  Function name:   ms1824_get_std_timing
*  Description:     get CEA/VESA video timing information
*  Entry:           [in]u8_vic, enum to MS1824_VIDEOFORMAT_E
*                   [out]ptTiming, point to VIDEOTIMING_T
* 
*  Returned value:  if input u8_vic valid return true,else return false
*  Remark:
***************************************************************/
MS1824_API BOOL ms1824_get_std_timing(UINT8 u8_vic, VIDEOTIMING_T * ptTiming);

/***************************************************************
*  Function name:   ms1824_match_std_timing
*  Description:     ms1824 match input timing from CEA/VESA
*  Entry:           [in]ptTiming
*                        u8_polarity, enum to MDTSYNCPOLARITY_E
*                        u16_htotal, sample by fosc clk 27M
*                        u16_vtotal, uint line
*                        u16_hsyncwidth, sample by fosc clk 27M
*                        u16_vsyncwidth, uint 1 line
*                        u16_pixclk, uint 10000Hz, mdt sample clk,const is fosc clk 27M 
*                        u16_vfreq, uint 0.01Hz
*                        others para, reserve
*
*                   [out]ptTiming
*                        u8_polarity, same to in para
*                        u16_htotal, sample by std pixel clk
*                        u16_vtotal, uint line, same to in para
*                        u16_hsyncwidth, sample by std pixel clk
*                        u16_vsyncwidth, uint 1 line, same to in para
*                        u16_pixclk, uint 10000Hz, std pixel clk
*                        u16_vfreq, uint 0.01Hz, same to in para
*                        u16_hactive, sample by std pixel clk
*                        u16_vactive, uint 1 line, from std table
*                        u16_hoffset, smaple by std pixel clk
*                        u16_voffset, uint 1 line, from std table
*
*  Returned value:  if match success return mode vic, else return VFMT_INVALID
*  Remark:
***************************************************************/
MS1824_API UINT8 ms1824_match_std_timing(VIDEOTIMING_T * ptTiming);

/***************************************************************
*  Function name: ms1824_get_vic
*  Description:   get video input format 
*  Input parameters: u8Path refer to MS1824VPATH_E
*                             u8VideoPort refer to MS1824VIDEO_PORT_E
*                    
*  Output parameters:  None
*  Returned value: UINT8, in case CVBS SV refer to MS1824_VIDEOTYPE_E else MS1824_AVVIDEOFORMAT_E
***************************************************************/
MS1824_API UINT8 ms1824_get_vic(UINT8 u8VideoPort, UINT8 u8Path);

/***************************************************************
*  Function name: ms1824_get_vic_for_component_video
*  Description:   get video input format for component video 
*                 for VGA / YPbPr / RGBs
*  Input parameters: u8Path refer to MS1824VPATH_E
*                    u8VideoPort refer to MS1824VIDEO_PORT_E
*                    pstTiming refer to VIDEOTIMING_T, 
*                              only valid when timing is stable
*                    
*  Output parameters:  None
*  Returned value: UINT8, refer to MS1824_VIDEOTYPE_E
***************************************************************/
MS1824_API UINT8 ms1824_get_vic_for_component_video(UINT8 u8Path, VIDEOTIMING_T *pstTiming);

/***************************************************************
*  Function name: ms1824_get_vic_for_composite_video
*  Description:   get video input format for cvbs or svideo
*  Input parameters: None
*                    
*  Output parameters:  None
*  Returned value: UINT8, refer to MS1824_AVVIDEOFORMAT_E
***************************************************************/
MS1824_API UINT8 ms1824_get_vic_for_composite_video(VOID);

/***************************************************************
*  Function name: ms1824_set_input_timing
*  Description:   set ms1824 input video timing
*  Input parameters: ptInTiming refer to VIDEOTIMING_T
*                             u8VideoPath refer to MS1824VIDEO_PORT_E    
*                             u8Path refer to MS1824VPATH_E
*                             u8Vic: in case of CVBS/SV, refer to MS1824_AVVIDEOFORMAT_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_input_timing(UINT8 u8VideoPath, UINT8 u8VideoPort, VIDEOTIMING_T* ptInTiming, UINT8 u8Vic);

/***************************************************************
*  Function name: ms1824_set_input_timing_for_composite_video
*  Description:   set ms1824 input video timing for cvbs or svideo
*  Input parameters: u8Vic: refer to MS1824_AVVIDEOFORMAT_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_input_timing_for_composite_video(UINT8 u8Vic);


/***************************************************************
*  Function name: ms1824_set_input_timing_for_component_video
*  Description:   set ms1824 input video timing for component video 
*                 without interlace mode support
*  Input parameters: ptInTiming refer to VIDEOTIMING_T
*                             u8VideoPath refer to MS1824VIDEO_PORT_E    
*                             u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_input_timing_for_component_video(UINT8 u8VideoPath, UINT8 u8VideoPort, VIDEOTIMING_T* ptInTiming);


/***************************************************************
*  Function name: ms1824_set_input_timing_for_component_interlace_video
*  Description:   set ms1824 input video timing for component video with 
*                 interlace mode support
*  Input parameters: ptInTiming refer to VIDEOTIMING_T
*                             u8VideoPath refer to MS1824VIDEO_PORT_E    
*                             u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_input_timing_for_component_interlace_video(UINT8 u8VideoPath, UINT8 u8VideoPort, VIDEOTIMING_T* ptInTiming);


/***************************************************************
*  Function name: ms1824_set_input_timing_for_digital
*  Description:   set ms1824 input video timing for digital
*  Input parameters: ptInTiming refer to VIDEOTIMING_T   
*                             u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_input_timing_for_digital(UINT8 u8VideoPath, VIDEOTIMING_T* ptInTimings);

/***************************************************************
*  Function name: ms1824_set_output_timing
*  Description:   set ms1824 output video timing
*  Input parameters: ptOutTiming refer to MS1824VIDEOOUTTIMCFG_T
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_output_timing(MS1824VIDEOOUTTIMCFG_T * ptOutTiming);

/***************************************************************
*  Function name: ms1824_set_output_timing_for_composite_video
*  Description:   set ms1824 output video timing for cvbs & svideo
*  Input parameters: ptOutTiming refer to MS1824VIDEOOUTTIMCFG_T
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_output_timing_for_composite_video(MS1824VIDEOOUTTIMCFG_T * ptOutTiming);

/***************************************************************
*  Function name: ms1824_set_output_timing_for_component_video
*  Description:   set ms1824 output video timing for component video
*  Input parameters: ptOutTiming refer to MS1824VIDEOOUTTIMCFG_T
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_output_timing_for_component_video(MS1824VIDEOOUTTIMCFG_T * ptOutTiming);

/***************************************************************
*  Function name: ms1824_set_output_timing_for_digital
*  Description:   set ms1824 output video timing for digital video
*  Input parameters: ptOutTiming refer to MS1824VIDEOOUTTIMCFG_T
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_output_timing_for_digital(MS1824VIDEOOUTTIMCFG_T * ptOutTiming);

/***************************************************************
*  Function name: ms1824_set_video_window
*  Description:   set ms1824 video path display window
*  Input parameters: ptWin refer to WINBORDER_T
*                             u8VideoPath refer to MS1824VIDEO_PORT_E    
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_video_window(UINT8 u8VideoPath, WINBORDER_T *ptWin);

/***************************************************************
*  Function name: ms1824_set_video2_alpha_ratio
*  Description:   set ms1824 video path2 display alpha ratio
*  Input parameters: u8ratio, range: 0 - 0x1f
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_video2_alpha_ratio(UINT8 u8ratio);

/***************************************************************
*  Function name: ms1824_set_tvd_mode
*  Description:   set ms1824 cvbs decoder mode
*  Input parameters: u8Mode refer to MS1824DECODEMODE_E
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_tvd_mode(UINT8 u8Mode);

/***************************************************************
*  Function name: ms1824_set_video_scaler
*  Description:   set ms1824 video scaler 
*  Input parameters: ptVideo1Scaler & ptVideo2Scaler refer to MS1824SCALER_T
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_video_scaler(MS1824SCALER_T *ptVideo1Scaler, MS1824SCALER_T *ptVideo2Scaler);

/***************************************************************
*  Function name: ms1824_display_trigger
*  Description:   trigger ms1824 for taking display changes  effective
*  Input parameters: None
*                    
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_display_trigger(VOID);

/***************************************************************
*  Function name: ms1824_sdk_version
*  Description:   get the SDK version
*  Input parameters: None
*                    
*  Output parameters:  None
*  Returned value: version string
***************************************************************/
MS1824_API CHAR* ms1824_sdk_version(VOID);

/***************************************************************
*  Function name: ms1824_video_freeze
*  Description:   video freeze or un-freeze
*  Input parameters: u8Path refer to MS1824VPATH_E
*                    bFreeze: TRUE for video freezing
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_video_freeze(UINT8 u8Path, BOOL bFreeze);

/***************************************************************
*  Function name: ms1824_set_rgb_adjust
*  Description:   adjustment for rgb input gain & offset
*  Input parameters: u8Path refer to MS1824VPATH_E
*                    ptRGB: refer to MS1824RGBADJ_T
*  Output parameters:  None
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_rgb_adjust(UINT8 u8Path, MS1824RGBADJ_T *ptRGB);

/***************************************************************
*  Function name: ms1824_get_rgb_adjust
*  Description:   get rgb input gain & offset
*  Input parameters: u8Path refer to MS1824VPATH_E
*                    
*  Output parameters:  ptRGB: refer to MS1824RGBADJ_T
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_get_rgb_adjust(UINT8 u8Path, MS1824RGBADJ_T *ptRGB);

/***************************************************************
*  Function name: ms1824_dac_powerdown
*  Description:   turn on/off video dac power
*  Input parameters: bOn, TRUE for off
*                    
*  Output parameters:  NULL
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_dac_powerdown(BOOL bOn);

/***************************************************************
*  Function name: ms1824_set_dvin_phase
*  Description:   set dvin phase
*  Input parameters: u8Phase, range: 0 - 31
*                    
*  Output parameters:  NULL
*  Notice: when DV clock changed, need to call this API
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_set_dvin_phase(UINT8 u8Phase);

/***************************************************************
*  Function name: ms1824_get_input_timing_for_digital
*  Description:   get input timing for digital port
*  Input parameters: None
*                    
*  Output parameters:  ptTiming, refer to VIDEOTIMING_T
*  NOTICE(Very Important Before using this API):
*        only support following timing parameters for reading:
*        htotal: need HS input
*        vtotal: need VS input
*        hactive: need HS & DE input
*        hactive start: need HS & VS & DE input
*        vactive start: need VS & DE input
*  Returned value: None
***************************************************************/
MS1824_API VOID ms1824_get_input_timing_for_digital(VIDEOTIMING_T* ptTiming);


UINT8 ms1824_get_pa_sel(void);



#ifdef __cplusplus
}
#endif

#endif  // __MACROSILICON_MS1824__H__
