cmake_minimum_required(VERSION 3.20)

# This firmware is always cross-compiled, including when opened by CMake Tools.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_program(ARM_GCC arm-none-eabi-gcc REQUIRED)
find_program(ARM_OBJCOPY arm-none-eabi-objcopy REQUIRED)
find_program(ARM_SIZE arm-none-eabi-size REQUIRED)
set(CMAKE_C_COMPILER "${ARM_GCC}")
set(CMAKE_ASM_COMPILER "${ARM_GCC}")
project(drone_gcc LANGUAGES C ASM)

# Strip old ARMCC debug records from the build copy only.
set(vendor_lib "${CMAKE_CURRENT_SOURCE_DIR}/sdklib/m0_sdklib.lib")
set(sdk "${CMAKE_CURRENT_BINARY_DIR}/ms1824.a")
add_custom_command(OUTPUT "${sdk}"
  COMMAND "${ARM_OBJCOPY}" --strip-debug "${vendor_lib}" "${sdk}"
  DEPENDS "${vendor_lib}" VERBATIM)
add_custom_target(ms1824_archive DEPENDS "${sdk}")

add_executable(drone-gcc
  gcc/startup.S
  ms8006/BSP/source/mculib_gpio.c
  ms8006/BSP/source/mculib_timer.c
  ms8006/BSP/source/mculib_peripheral.c
  ms8006/BSP/source/mculib_i2c.c
  ms8006/BSP/source/mculib_spi.c
  ms8006/CMSIS/Device/XMC/HW32L003/Source/system_HW32l003.c
  ms8006/HW32L003_HAL_Driver/Src/HW32l003_hal_gpio.c
  ms8006/HW32L003_HAL_Driver/Src/HW32l003_hal_flash.c
  ms8006/HW32L003_HAL_Driver/Src/HW32l003_hal.c
  main.c
  user_timing_table.c
  APP/app_ms7200.c
  APP/video_router.c
  APP/app_oled.c
  ms7200_sdk/ms7200.c
  ms7200_sdk/dvout/ms7200_drv_dvout.c
  ms7200_sdk/hdmi_rx/ms7200_drv_hdmi_rx.c
  ms7200_sdk/misc/ms7200_drv_misc.c
  ms7200_sdk/misc/ms7200_mpi.c
)
set_target_properties(drone-gcc PROPERTIES SUFFIX ".elf")
add_dependencies(drone-gcc ms1824_archive)
target_include_directories(drone-gcc PRIVATE
  ms8006/HW32L003_HAL_Driver/Inc
  ms8006/CMSIS/Device/XMC/HW32L003/Include
  ms8006/CMSIS/Include
  ms8006/BSP/header
  APP
  sdklib
  ms7200_sdk/dvout
  ms7200_sdk/hdmi_rx
  ms7200_sdk/inc
  ms7200_sdk/misc
  gcc/cmsis
)

# Match the M0 SDK ABI, in particular its small enums and 2-byte wchar_t.
set(cpu -mcpu=cortex-m0plus -mthumb -mfloat-abi=soft)
target_compile_definitions(drone-gcc PRIVATE _PLATFORM_ARM_)
target_compile_options(drone-gcc PRIVATE ${cpu} -Os -g3
  $<$<COMPILE_LANGUAGE:C>:-std=gnu99> -fshort-enums -fshort-wchar
  -ffunction-sections -fdata-sections -fno-strict-aliasing)

set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/gcc/hw32l003f8.ld")
set_property(TARGET drone-gcc APPEND PROPERTY LINK_DEPENDS "${linker_script}")
target_link_options(drone-gcc PRIVATE ${cpu} -nostdlib "-T${linker_script}"
  -Wl,-z,noexecstack,--gc-sections,--print-memory-usage,-Map=drone-gcc.map)
target_link_libraries(drone-gcc PRIVATE -Wl,--start-group "${sdk}" c_nano gcc -Wl,--end-group)

add_custom_command(TARGET drone-gcc POST_BUILD
  BYPRODUCTS drone-gcc.hex drone-gcc.bin drone-gcc.map
  COMMAND "${ARM_SIZE}" $<TARGET_FILE:drone-gcc>
  COMMAND "${ARM_OBJCOPY}" -O ihex $<TARGET_FILE:drone-gcc> drone-gcc.hex
  COMMAND "${ARM_OBJCOPY}" -O binary $<TARGET_FILE:drone-gcc> drone-gcc.bin
  VERBATIM)
