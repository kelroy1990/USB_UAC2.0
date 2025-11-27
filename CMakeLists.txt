# CROSS COMPILER SETTING
SET(CMAKE_SYSTEM_NAME Generic)
CMAKE_MINIMUM_REQUIRED (VERSION 3.10.0)

# THE VERSION NUMBER
SET (Tutorial_VERSION_MAJOR 1)
SET (Tutorial_VERSION_MINOR 0)

if (DEFINED ENV{SdkRootDirPath})
	SET(SdkRootDirPath "$ENV{SdkRootDirPath}")
endif()

if (NOT DEFINED SdkRootDirPath)
	MESSAGE(FATAL_ERROR "SDK path could not be determined. Please update SdkRootDirPath value from your CMake presets file(s).")
endif()

# ENABLE ASM
ENABLE_LANGUAGE(ASM)

# RESET FLAG VALUES
SET(CMAKE_ASM_FLAGS_DEBUG "")
SET(CMAKE_ASM_FLAGS_RELEASE "")
SET(CMAKE_C_FLAGS_DEBUG "")
SET(CMAKE_C_FLAGS_RELEASE "")
SET(CMAKE_CXX_FLAGS_DEBUG "")
SET(CMAKE_CXX_FLAGS_RELEASE "")
SET(CMAKE_EXE_LINKER_FLAGS_DEBUG "")
SET(CMAKE_EXE_LINKER_FLAGS_RELEASE "")

SET(CMAKE_STATIC_LIBRARY_PREFIX)
SET(CMAKE_STATIC_LIBRARY_SUFFIX)

SET(CMAKE_EXECUTABLE_LIBRARY_PREFIX)
SET(CMAKE_EXECUTABLE_LIBRARY_SUFFIX)

# CURRENT DIRECTORY
SET(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

SET(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
SET(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})

set(CMAKE_USER_MAKE_RULES_OVERRIDE "user_override.cmake")

project(evkbimxrt1050_dev_audio_speaker_bm)
set(MCUX_SDK_PROJECT_NAME evkbimxrt1050_dev_audio_speaker_bm.elf)

include(${ProjDirPath}/flags.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} "${ProjDirPath}/CMSIS/core_cm7.h"
"${ProjDirPath}/CMSIS/cmsis_version.h"
"${ProjDirPath}/CMSIS/cmsis_gcc.h"
"${ProjDirPath}/CMSIS/cmsis_compiler.h"
"${ProjDirPath}/CMSIS/m-profile/cmsis_gcc_m.h"
"${ProjDirPath}/CMSIS/m-profile/armv7m_mpu.h"
"${ProjDirPath}/CMSIS/m-profile/armv7m_cachel1.h"
"${ProjDirPath}/board/clock_config.h"
"${ProjDirPath}/board/clock_config.c"
"${ProjDirPath}/board/board.h"
"${ProjDirPath}/board/board.c"
"${ProjDirPath}/codec/fsl_wm8960.h"
"${ProjDirPath}/codec/fsl_wm8960.c"
"${ProjDirPath}/codec/fsl_codec_i2c.h"
"${ProjDirPath}/codec/fsl_codec_i2c.c"
"${ProjDirPath}/codec/fsl_codec_common.h"
"${ProjDirPath}/codec/fsl_codec_common.c"
"${ProjDirPath}/codec/port/fsl_codec_adapter.h"
"${ProjDirPath}/codec/port/fsl_codec_adapter.c"
"${ProjDirPath}/codec/port/wm8960/fsl_codec_wm8960_adapter.h"
"${ProjDirPath}/codec/port/wm8960/fsl_codec_wm8960_adapter.c"
"${ProjDirPath}/component/uart/fsl_adapter_uart.h"
"${ProjDirPath}/component/uart/fsl_adapter_lpuart.c"
"${ProjDirPath}/component/osa/fsl_os_abstraction_bm.h"
"${ProjDirPath}/component/osa/fsl_os_abstraction_bm.c"
"${ProjDirPath}/component/osa/fsl_os_abstraction.h"
"${ProjDirPath}/component/i2c/fsl_adapter_lpi2c.c"
"${ProjDirPath}/component/i2c/fsl_adapter_i2c.h"
"${ProjDirPath}/component/lists/fsl_component_generic_list.h"
"${ProjDirPath}/component/lists/fsl_component_generic_list.c"
"${ProjDirPath}/component/audio/fsl_adapter_sai.c"
"${ProjDirPath}/component/audio/fsl_adapter_audio.h"
"${ProjDirPath}/device/system_MIMXRT1052.h"
"${ProjDirPath}/device/system_MIMXRT1052.c"
"${ProjDirPath}/device/MIMXRT1052_features.h"
"${ProjDirPath}/device/MIMXRT1052_COMMON.h"
"${ProjDirPath}/device/MIMXRT1052.h"
"${ProjDirPath}/device/fsl_device_registers.h"
"${ProjDirPath}/device/periph/PERI_XTALOSC24M.h"
"${ProjDirPath}/device/periph/PERI_XBARB.h"
"${ProjDirPath}/device/periph/PERI_XBARA.h"
"${ProjDirPath}/device/periph/PERI_WDOG.h"
"${ProjDirPath}/device/periph/PERI_USDHC.h"
"${ProjDirPath}/device/periph/PERI_USB_ANALOG.h"
"${ProjDirPath}/device/periph/PERI_USBPHY.h"
"${ProjDirPath}/device/periph/PERI_USBNC.h"
"${ProjDirPath}/device/periph/PERI_USB.h"
"${ProjDirPath}/device/periph/PERI_TSC.h"
"${ProjDirPath}/device/periph/PERI_TRNG.h"
"${ProjDirPath}/device/periph/PERI_TMR.h"
"${ProjDirPath}/device/periph/PERI_TEMPMON.h"
"${ProjDirPath}/device/periph/PERI_SRC.h"
"${ProjDirPath}/device/periph/PERI_SPDIF.h"
"${ProjDirPath}/device/periph/PERI_SNVS.h"
"${ProjDirPath}/device/periph/PERI_SEMC.h"
"${ProjDirPath}/device/periph/PERI_RTWDOG.h"
"${ProjDirPath}/device/periph/PERI_ROMC.h"
"${ProjDirPath}/device/periph/PERI_PXP.h"
"${ProjDirPath}/device/periph/PERI_PWM.h"
"${ProjDirPath}/device/periph/PERI_PMU.h"
"${ProjDirPath}/device/periph/PERI_PIT.h"
"${ProjDirPath}/device/periph/PERI_PGC.h"
"${ProjDirPath}/device/periph/PERI_OCOTP.h"
"${ProjDirPath}/device/periph/PERI_LPUART.h"
"${ProjDirPath}/device/periph/PERI_LPSPI.h"
"${ProjDirPath}/device/periph/PERI_LPI2C.h"
"${ProjDirPath}/device/periph/PERI_LCDIF.h"
"${ProjDirPath}/device/periph/PERI_KPP.h"
"${ProjDirPath}/device/periph/PERI_IOMUXC_SNVS_GPR.h"
"${ProjDirPath}/device/periph/PERI_IOMUXC_SNVS.h"
"${ProjDirPath}/device/periph/PERI_IOMUXC_GPR.h"
"${ProjDirPath}/device/periph/PERI_IOMUXC.h"
"${ProjDirPath}/device/periph/PERI_I2S.h"
"${ProjDirPath}/device/periph/PERI_GPT.h"
"${ProjDirPath}/device/periph/PERI_GPIO.h"
"${ProjDirPath}/device/periph/PERI_GPC.h"
"${ProjDirPath}/device/periph/PERI_FLEXSPI.h"
"${ProjDirPath}/device/periph/PERI_FLEXRAM.h"
"${ProjDirPath}/device/periph/PERI_FLEXIO.h"
"${ProjDirPath}/device/periph/PERI_EWM.h"
"${ProjDirPath}/device/periph/PERI_ENET.h"
"${ProjDirPath}/device/periph/PERI_ENC.h"
"${ProjDirPath}/device/periph/PERI_DMAMUX.h"
"${ProjDirPath}/device/periph/PERI_DMA.h"
"${ProjDirPath}/device/periph/PERI_DCP.h"
"${ProjDirPath}/device/periph/PERI_DCDC.h"
"${ProjDirPath}/device/periph/PERI_CSU.h"
"${ProjDirPath}/device/periph/PERI_CSI.h"
"${ProjDirPath}/device/periph/PERI_CMP.h"
"${ProjDirPath}/device/periph/PERI_CM7_MCM.h"
"${ProjDirPath}/device/periph/PERI_CCM_ANALOG.h"
"${ProjDirPath}/device/periph/PERI_CCM.h"
"${ProjDirPath}/device/periph/PERI_CAN.h"
"${ProjDirPath}/device/periph/PERI_BEE.h"
"${ProjDirPath}/device/periph/PERI_AOI.h"
"${ProjDirPath}/device/periph/PERI_AIPSTZ.h"
"${ProjDirPath}/device/periph/PERI_ADC_ETC.h"
"${ProjDirPath}/device/periph/PERI_ADC.h"
"${ProjDirPath}/drivers/fsl_src.h"
"${ProjDirPath}/drivers/fsl_src.c"
"${ProjDirPath}/drivers/fsl_sai_edma.h"
"${ProjDirPath}/drivers/fsl_sai_edma.c"
"${ProjDirPath}/drivers/fsl_sai.h"
"${ProjDirPath}/drivers/fsl_sai.c"
"${ProjDirPath}/drivers/fsl_pmu.h"
"${ProjDirPath}/drivers/fsl_pmu.c"
"${ProjDirPath}/drivers/fsl_lpuart.h"
"${ProjDirPath}/drivers/fsl_lpuart.c"
"${ProjDirPath}/drivers/fsl_lpi2c.h"
"${ProjDirPath}/drivers/fsl_lpi2c.c"
"${ProjDirPath}/drivers/fsl_iomuxc.h"
"${ProjDirPath}/drivers/fsl_gpio.h"
"${ProjDirPath}/drivers/fsl_gpio.c"
"${ProjDirPath}/drivers/fsl_gpc.h"
"${ProjDirPath}/drivers/fsl_gpc.c"
"${ProjDirPath}/drivers/fsl_edma.h"
"${ProjDirPath}/drivers/fsl_edma.c"
"${ProjDirPath}/drivers/fsl_dmamux.h"
"${ProjDirPath}/drivers/fsl_dmamux.c"
"${ProjDirPath}/drivers/fsl_dcdc.h"
"${ProjDirPath}/drivers/fsl_dcdc.c"
"${ProjDirPath}/drivers/fsl_common_arm.h"
"${ProjDirPath}/drivers/fsl_common_arm.c"
"${ProjDirPath}/drivers/fsl_common.h"
"${ProjDirPath}/drivers/fsl_common.c"
"${ProjDirPath}/drivers/fsl_clock.h"
"${ProjDirPath}/drivers/fsl_clock.c"
"${ProjDirPath}/drivers/fsl_cache.h"
"${ProjDirPath}/drivers/fsl_cache.c"
"${ProjDirPath}/source/usb_device_descriptor.h"
"${ProjDirPath}/source/usb_device_descriptor.c"
"${ProjDirPath}/source/usb_device_config.h"
"${ProjDirPath}/source/usb_audio_config.h"
"${ProjDirPath}/source/semihost_hardfault.c"
"${ProjDirPath}/source/pin_mux.h"
"${ProjDirPath}/source/pin_mux.c"
"${ProjDirPath}/source/mcux_config.h"
"${ProjDirPath}/source/hardware_init.c"
"${ProjDirPath}/source/fsl_os_abstraction_config.h"
"${ProjDirPath}/source/audio_speaker.h"
"${ProjDirPath}/source/audio_speaker.c"
"${ProjDirPath}/source/app.h"
"${ProjDirPath}/startup/startup_mimxrt1052.c"
"${ProjDirPath}/usb/phy/usb_phy.h"
"${ProjDirPath}/usb/phy/usb_phy.c"
"${ProjDirPath}/usb/include/usb_spec.h"
"${ProjDirPath}/usb/include/usb_misc.h"
"${ProjDirPath}/usb/include/usb.h"
"${ProjDirPath}/usb/device/usb_device_ehci.h"
"${ProjDirPath}/usb/device/usb_device_ehci.c"
"${ProjDirPath}/usb/device/usb_device_dci.h"
"${ProjDirPath}/usb/device/usb_device_dci.c"
"${ProjDirPath}/usb/device/usb_device_ch9.h"
"${ProjDirPath}/usb/device/usb_device_ch9.c"
"${ProjDirPath}/usb/device/usb_device.h"
"${ProjDirPath}/usb/device/class/usb_device_class.h"
"${ProjDirPath}/usb/device/class/usb_device_class.c"
"${ProjDirPath}/usb/device/class/usb_device_audio.h"
"${ProjDirPath}/usb/device/class/usb_device_audio.c"
"${ProjDirPath}/utilities/fsl_memcpy.S"
"${ProjDirPath}/utilities/fsl_assert.h"
"${ProjDirPath}/utilities/fsl_assert.c"
"${ProjDirPath}/utilities/str/fsl_str.h"
"${ProjDirPath}/utilities/str/fsl_str.c"
"${ProjDirPath}/utilities/debug_console_lite/fsl_debug_console.h"
"${ProjDirPath}/utilities/debug_console_lite/fsl_debug_console.c"
"${ProjDirPath}/xip/fsl_flexspi_nor_boot.h"
"${ProjDirPath}/xip/fsl_flexspi_nor_boot.c"
"${ProjDirPath}/xip/evkbimxrt1050_flexspi_nor_config.h"
"${ProjDirPath}/xip/evkbimxrt1050_flexspi_nor_config.c"
"${ProjDirPath}/xip/dcd.h"
"${ProjDirPath}/xip/dcd.c"
)




if(${LIBRARY_TYPE} STREQUAL "REDLIB")
    target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $ENV{ARMGCC_DIR}/redlib/include)
endif()

set(c_include_directories "${ProjDirPath}/source"
"${ProjDirPath}/xip"
"${ProjDirPath}/drivers"
"${ProjDirPath}/CMSIS"
"${ProjDirPath}/CMSIS/m-profile"
"${ProjDirPath}/device"
"${ProjDirPath}/device/periph"
"${ProjDirPath}/utilities"
"${ProjDirPath}/component/lists"
"${ProjDirPath}/utilities/str"
"${ProjDirPath}/utilities/debug_console_lite"
"${ProjDirPath}/codec"
"${ProjDirPath}/codec/port"
"${ProjDirPath}/codec/port/wm8960"
"${ProjDirPath}/component/i2c"
"${ProjDirPath}/component/uart"
"${ProjDirPath}/component/audio"
"${ProjDirPath}/component/osa/config"
"${ProjDirPath}/component/osa"
"${ProjDirPath}/usb/include"
"${ProjDirPath}/usb/device"
"${ProjDirPath}/usb/device/class"
"${ProjDirPath}/usb/phy"
"${ProjDirPath}/board"
"${ProjDirPath}/source/config/device/ehci"
)


target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C>:${c_include_directories}>)

set(cpp_include_directories "")


target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${cpp_include_directories}>)

set(include_files "")


target_precompile_headers(${MCUX_SDK_PROJECT_NAME} PRIVATE ${include_files})

set(link_directories "")


set(link_libraries "")


target_link_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE ${link_directories})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES} ${link_libraries})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)





