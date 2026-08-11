# Final Solution Baseline

Status: Final
Date: 2026-08-11

This directory is the final source baseline for the HDMI-to-BT.656 solution.

## Active Configuration

- MS1824 output: CEA-21 720x576 interlaced
- Field rate: 50 fields/s
- Pixel clock: 27 MHz
- Total timing: 1728 x 625
- OLED BT.656 field decoding: register 0x0C = 0x01
- OLED V2.1 scan mode: register 0xDB = 0x0F
- OLED PWM brightness: register 0x9C = 0xE0
- OLED VCOM enable: register 0xAF = 0x09 after video settle delay
- Video top and bottom border: 86 lines each
- IR presence detect: PD6 input, active low, no internal pull
- Source priority: HDMI first, then IR
- No valid HDMI or IR input: both video paths disabled and OLED put to sleep
- Every source activation or source change reinitializes the OLED input profile

## Build Output

Keil project: DRONE_HDMI2BT656_CLEAN.uvprojx

Firmware image: Objects/DRONE_HDMI2BT656_CLEAN.axf
