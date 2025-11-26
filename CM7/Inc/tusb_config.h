/*
 * tusb_config.h - TinyUSB configuration for STM32H745 UAC2 High-Speed
 */

#ifndef TUSB_CONFIG_H_
#define TUSB_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

//--------------------------------------------------------------------+
// Board Specific Configuration
//--------------------------------------------------------------------+

// RHPort number used for device: 0 = OTG_FS, 1 = OTG_HS
// STM32H745I-DISCO: Using USB_OTG_HS (Port 1)
#define BOARD_TUD_RHPORT      1

// RHPort max operational speed
#define BOARD_TUD_MAX_SPEED   OPT_MODE_HIGH_SPEED

//--------------------------------------------------------------------
// Common Configuration
//--------------------------------------------------------------------

// MCU type - STM32H7
#define CFG_TUSB_MCU          OPT_MCU_STM32H7

// Use FreeRTOS
#define CFG_TUSB_OS           OPT_OS_FREERTOS

// Debug level (0-3)
#define CFG_TUSB_DEBUG        0

// Enable Device stack
#define CFG_TUD_ENABLED       1

// Default is max speed that hardware controller could support with on-chip PHY
#define CFG_TUD_MAX_SPEED     BOARD_TUD_MAX_SPEED

// USB DMA on STM32H7 can only access specific SRAM regions
// Place USB buffers in AXI SRAM (0x24000000)
#define CFG_TUSB_MEM_SECTION  __attribute__ ((section(".bss.usb_ram")))
#define CFG_TUSB_MEM_ALIGN    __attribute__ ((aligned(4)))

//--------------------------------------------------------------------
// DEVICE CONFIGURATION
//--------------------------------------------------------------------

#define CFG_TUD_ENDPOINT0_SIZE    64

//------------- CLASS -------------//
#define CFG_TUD_CDC               0
#define CFG_TUD_MSC               0
#define CFG_TUD_HID               0
#define CFG_TUD_MIDI              0
#define CFG_TUD_AUDIO             1
#define CFG_TUD_VENDOR            0

//--------------------------------------------------------------------
// AUDIO CLASS DRIVER CONFIGURATION
//--------------------------------------------------------------------

// Audio format type I specifications
// For a synthesizer, we typically want high quality output
#define CFG_TUD_AUDIO_FUNC_1_MAX_SAMPLE_RATE          48000

// Number of Standard AS Interface Descriptors (Interfaces with 0 EPs = 1 +
// Interfaces with EPs = 1 per format)
// We'll use 2 formats: 16-bit and 24-bit
#define CFG_TUD_AUDIO_FUNC_1_N_FORMATS                2

// Output only (from device to host = microphone/synthesizer output)
#define CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX            2
#define CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_RX            0

// 16bit in 16bit slots (Format 1)
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_N_BYTES_PER_SAMPLE_TX    2
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_RESOLUTION_TX            16

// 24bit in 32bit slots (Format 2)
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_2_N_BYTES_PER_SAMPLE_TX    4
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_2_RESOLUTION_TX            24

// Enable EP IN (device to host - audio output from synth)
#define CFG_TUD_AUDIO_ENABLE_EP_IN                    1
#define CFG_TUD_AUDIO_ENABLE_EP_OUT                   0

// Enable interrupt endpoint for volume control notifications
#define CFG_TUD_AUDIO_ENABLE_INTERRUPT_EP             1

// UAC2 (High-Speed) Endpoint size calculation
// Formula: sample_rate * bytes_per_sample * channels / 8000 (HS microframes) + 1 extra sample
#define CFG_TUD_AUDIO20_FUNC_1_FORMAT_1_EP_SZ_IN   TUD_AUDIO_EP_SIZE(true, CFG_TUD_AUDIO_FUNC_1_MAX_SAMPLE_RATE, CFG_TUD_AUDIO_FUNC_1_FORMAT_1_N_BYTES_PER_SAMPLE_TX, CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX)
#define CFG_TUD_AUDIO20_FUNC_1_FORMAT_2_EP_SZ_IN   TUD_AUDIO_EP_SIZE(true, CFG_TUD_AUDIO_FUNC_1_MAX_SAMPLE_RATE, CFG_TUD_AUDIO_FUNC_1_FORMAT_2_N_BYTES_PER_SAMPLE_TX, CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX)

// Maximum EP IN size for all AS alternate settings used
#define CFG_TUD_AUDIO_FUNC_1_EP_IN_SZ_MAX         TU_MAX(CFG_TUD_AUDIO20_FUNC_1_FORMAT_1_EP_SZ_IN, CFG_TUD_AUDIO20_FUNC_1_FORMAT_2_EP_SZ_IN)

// Software buffer size - needs to be larger for flow control
// For HS: read FIFO every 1ms (8 microframes), so buffer 32x for safety
#define CFG_TUD_AUDIO_FUNC_1_EP_IN_SW_BUF_SZ      (32 * CFG_TUD_AUDIO_FUNC_1_EP_IN_SZ_MAX)

#ifdef __cplusplus
}
#endif

#endif /* TUSB_CONFIG_H_ */
