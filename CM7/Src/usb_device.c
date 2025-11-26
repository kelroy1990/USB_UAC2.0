/*
 * usb_device.c - USB Device initialization for TinyUSB on STM32H745
 */

#include "stm32h7xx_hal.h"
#include "tusb.h"
#include "usb_descriptors.h"

// USB OTG HS handle
PCD_HandleTypeDef hpcd_USB_OTG_HS;

//--------------------------------------------------------------------+
// USB OTG HS Clock Configuration (48 MHz from PLL3)
//--------------------------------------------------------------------+
static void USB_Clock_Config(void)
{
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

    // Configure USB clock source from PLL3Q
    // PLL3 input = HSE/M = 25MHz/5 = 5MHz
    // PLL3 VCO = 5MHz * N = 5MHz * 48 = 240MHz
    // PLL3Q = 240MHz / 5 = 48MHz
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USB;
    PeriphClkInitStruct.PLL3.PLL3M = 5;
    PeriphClkInitStruct.PLL3.PLL3N = 48;
    PeriphClkInitStruct.PLL3.PLL3P = 2;
    PeriphClkInitStruct.PLL3.PLL3Q = 5;
    PeriphClkInitStruct.PLL3.PLL3R = 2;
    PeriphClkInitStruct.PLL3.PLL3RGE = RCC_PLL3VCIRANGE_2;
    PeriphClkInitStruct.PLL3.PLL3VCOSEL = RCC_PLL3VCOWIDE;
    PeriphClkInitStruct.PLL3.PLL3FRACN = 0;
    PeriphClkInitStruct.UsbClockSelection = RCC_USBCLKSOURCE_PLL3;

    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
        // Clock configuration error
        while(1);
    }
}

//--------------------------------------------------------------------+
// USB OTG HS GPIO Configuration
//--------------------------------------------------------------------+
static void USB_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Enable GPIO clocks
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOI_CLK_ENABLE();

    // For STM32H745I-DISCO with USB HS using internal FS PHY:
    // The board uses USB_OTG_HS with internal Full-Speed PHY
    // PA11 = USB_OTG_HS_DM (or USB_OTG_FS_DM on some configurations)
    // PA12 = USB_OTG_HS_DP (or USB_OTG_FS_DP on some configurations)

    // If using USB HS with ULPI PHY (not available on Discovery without external PHY):
    // This configuration is for internal FS PHY mode on USB_OTG_HS peripheral

    // Configure DM/DP pins for USB OTG HS in FS mode
    // On H745I-DISCO, check the actual pins used - typically:
    // USB_OTG_FS uses PA11/PA12
    // USB_OTG_HS with internal FS PHY uses PB14/PB15

    // Using USB_OTG_HS with internal Full-Speed PHY (PB14=DM, PB15=DP)
    GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF12_OTG2_FS;  // USB OTG HS in FS mode
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

//--------------------------------------------------------------------+
// USB Device Initialization
//--------------------------------------------------------------------+
void USB_Device_Init(void)
{
    // Configure USB clock
    USB_Clock_Config();

    // Configure GPIO
    USB_GPIO_Config();

    // Enable USB OTG HS clock
    __HAL_RCC_USB_OTG_HS_CLK_ENABLE();

    // Disable ULPI clock (using internal FS PHY)
    __HAL_RCC_USB_OTG_HS_ULPI_CLK_DISABLE();

    // Set USB HS interrupt priority (lower than configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY)
    HAL_NVIC_SetPriority(OTG_HS_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(OTG_HS_IRQn);

    // Initialize TinyUSB
    tusb_rhport_init_t dev_init = {
        .role = TUSB_ROLE_DEVICE,
        .speed = TUSB_SPEED_HIGH
    };
    tusb_init(BOARD_TUD_RHPORT, &dev_init);
}

//--------------------------------------------------------------------+
// USB OTG HS IRQ Handler
//--------------------------------------------------------------------+
void OTG_HS_IRQHandler(void)
{
    tud_int_handler(BOARD_TUD_RHPORT);
}

//--------------------------------------------------------------------+
// TinyUSB Board API (required callbacks)
//--------------------------------------------------------------------+

// For FreeRTOS delay
#include "FreeRTOS.h"
#include "task.h"

void tusb_time_delay_ms_api(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

//--------------------------------------------------------------------+
// Audio Class Callbacks
//--------------------------------------------------------------------+

// Sample rates supported
static const uint32_t sample_rates[] = {44100, 48000};
#define N_SAMPLE_RATES (sizeof(sample_rates) / sizeof(sample_rates[0]))

// Current settings
static uint32_t current_sample_rate = 48000;
static int16_t volume[CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX + 1] = {0}; // +1 for master
static uint8_t mute[CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX + 1] = {0};

// Resolution per format
static const uint8_t resolutions_per_format[CFG_TUD_AUDIO_FUNC_1_N_FORMATS] = {
    CFG_TUD_AUDIO_FUNC_1_FORMAT_1_RESOLUTION_TX,
    CFG_TUD_AUDIO_FUNC_1_FORMAT_2_RESOLUTION_TX
};
static uint8_t current_resolution = 16;

// Audio buffer for synthesis output
static int32_t audio_buffer[CFG_TUD_AUDIO_FUNC_1_EP_IN_SW_BUF_SZ / 4];

//--------------------------------------------------------------------+
// Clock control
//--------------------------------------------------------------------+
static bool audio_clock_get_request(uint8_t rhport, audio20_control_request_t const *request)
{
    if (request->bControlSelector == AUDIO20_CS_CTRL_SAM_FREQ)
    {
        if (request->bRequest == AUDIO20_CS_REQ_CUR)
        {
            audio20_control_cur_4_t curf = {(int32_t)current_sample_rate};
            return tud_audio_buffer_and_schedule_control_xfer(rhport,
                (tusb_control_request_t const *)request, &curf, sizeof(curf));
        }
        else if (request->bRequest == AUDIO20_CS_REQ_RANGE)
        {
            audio20_control_range_4_n_t(N_SAMPLE_RATES) rangef = {
                .wNumSubRanges = N_SAMPLE_RATES
            };
            for (uint8_t i = 0; i < N_SAMPLE_RATES; i++)
            {
                rangef.subrange[i].bMin = (int32_t)sample_rates[i];
                rangef.subrange[i].bMax = (int32_t)sample_rates[i];
                rangef.subrange[i].bRes = 0;
            }
            return tud_audio_buffer_and_schedule_control_xfer(rhport,
                (tusb_control_request_t const *)request, &rangef, sizeof(rangef));
        }
    }
    else if (request->bControlSelector == AUDIO20_CS_CTRL_CLK_VALID &&
             request->bRequest == AUDIO20_CS_REQ_CUR)
    {
        audio20_control_cur_1_t cur_valid = {.bCur = 1};
        return tud_audio_buffer_and_schedule_control_xfer(rhport,
            (tusb_control_request_t const *)request, &cur_valid, sizeof(cur_valid));
    }
    return false;
}

static bool audio_clock_set_request(uint8_t rhport, audio20_control_request_t const *request, uint8_t const *buf)
{
    (void)rhport;

    if (request->bControlSelector == AUDIO20_CS_CTRL_SAM_FREQ &&
        request->bRequest == AUDIO20_CS_REQ_CUR)
    {
        current_sample_rate = (uint32_t)((audio20_control_cur_4_t const *)buf)->bCur;
        return true;
    }
    return false;
}

//--------------------------------------------------------------------+
// Feature unit control
//--------------------------------------------------------------------+
static bool audio_feature_unit_get_request(uint8_t rhport, audio20_control_request_t const *request)
{
    if (request->bControlSelector == AUDIO20_FU_CTRL_MUTE &&
        request->bRequest == AUDIO20_CS_REQ_CUR)
    {
        audio20_control_cur_1_t mute1 = {.bCur = mute[request->bChannelNumber]};
        return tud_audio_buffer_and_schedule_control_xfer(rhport,
            (tusb_control_request_t const *)request, &mute1, sizeof(mute1));
    }
    else if (request->bControlSelector == AUDIO20_FU_CTRL_VOLUME)
    {
        if (request->bRequest == AUDIO20_CS_REQ_RANGE)
        {
            audio20_control_range_2_n_t(1) range_vol = {
                .wNumSubRanges = 1,
                .subrange[0] = {.bMin = -12800, .bMax = 0, .bRes = 256}  // -50dB to 0dB, 1dB steps
            };
            return tud_audio_buffer_and_schedule_control_xfer(rhport,
                (tusb_control_request_t const *)request, &range_vol, sizeof(range_vol));
        }
        else if (request->bRequest == AUDIO20_CS_REQ_CUR)
        {
            audio20_control_cur_2_t cur_vol = {.bCur = volume[request->bChannelNumber]};
            return tud_audio_buffer_and_schedule_control_xfer(rhport,
                (tusb_control_request_t const *)request, &cur_vol, sizeof(cur_vol));
        }
    }
    return false;
}

static bool audio_feature_unit_set_request(uint8_t rhport, audio20_control_request_t const *request, uint8_t const *buf)
{
    (void)rhport;

    if (request->bControlSelector == AUDIO20_FU_CTRL_MUTE &&
        request->bRequest == AUDIO20_CS_REQ_CUR)
    {
        mute[request->bChannelNumber] = ((audio20_control_cur_1_t const *)buf)->bCur;
        return true;
    }
    else if (request->bControlSelector == AUDIO20_FU_CTRL_VOLUME &&
             request->bRequest == AUDIO20_CS_REQ_CUR)
    {
        volume[request->bChannelNumber] = ((audio20_control_cur_2_t const *)buf)->bCur;
        return true;
    }
    return false;
}

//--------------------------------------------------------------------+
// TinyUSB Audio Callbacks
//--------------------------------------------------------------------+

bool tud_audio_get_req_entity_cb(uint8_t rhport, tusb_control_request_t const *p_request)
{
    audio20_control_request_t const *request = (audio20_control_request_t const *)p_request;

    if (request->bEntityID == UAC2_ENTITY_CLOCK)
    {
        return audio_clock_get_request(rhport, request);
    }
    if (request->bEntityID == UAC2_ENTITY_SYNTH_FEATURE_UNIT)
    {
        return audio_feature_unit_get_request(rhport, request);
    }
    return false;
}

bool tud_audio_set_req_entity_cb(uint8_t rhport, tusb_control_request_t const *p_request, uint8_t *buf)
{
    audio20_control_request_t const *request = (audio20_control_request_t const *)p_request;

    if (request->bEntityID == UAC2_ENTITY_CLOCK)
    {
        return audio_clock_set_request(rhport, request, buf);
    }
    if (request->bEntityID == UAC2_ENTITY_SYNTH_FEATURE_UNIT)
    {
        return audio_feature_unit_set_request(rhport, request, buf);
    }
    return false;
}

bool tud_audio_set_req_ep_cb(uint8_t rhport, tusb_control_request_t const *p_request, uint8_t *pBuff)
{
    (void)rhport;
    (void)p_request;
    (void)pBuff;
    return false;
}

bool tud_audio_get_req_ep_cb(uint8_t rhport, tusb_control_request_t const *p_request)
{
    (void)rhport;
    (void)p_request;
    return false;
}

bool tud_audio_set_itf_close_ep_cb(uint8_t rhport, tusb_control_request_t const *p_request)
{
    (void)rhport;
    (void)p_request;
    return true;
}

bool tud_audio_set_itf_cb(uint8_t rhport, tusb_control_request_t const *p_request)
{
    (void)rhport;
    uint8_t const alt = tu_u16_low(p_request->wValue);

    if (alt != 0)
    {
        current_resolution = resolutions_per_format[alt - 1];
    }
    return true;
}

//--------------------------------------------------------------------+
// Audio Task - Generate test tone
//--------------------------------------------------------------------+
static uint32_t audio_phase = 0;

void USB_Audio_Task(void)
{
    // Generate a simple test tone (440Hz sine wave)
    // This should be replaced with actual synthesizer output

    if (!tud_audio_mounted()) return;

    // Calculate samples per frame based on current sample rate
    // For HS: 8 microframes per ms, so samples_per_frame = sample_rate / 8000
    uint32_t samples_per_frame = current_sample_rate / 8000;

    // Check if there's space in the buffer
    uint32_t bytes_needed = samples_per_frame * CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX * (current_resolution / 8);
    tu_fifo_t* ep_in_ff = tud_audio_get_ep_in_ff();
    if (ep_in_ff == NULL || tu_fifo_remaining(ep_in_ff) < bytes_needed)
    {
        return;
    }

    // Generate audio
    if (current_resolution == 16)
    {
        int16_t *buf = (int16_t *)audio_buffer;
        for (uint32_t i = 0; i < samples_per_frame; i++)
        {
            // Simple 440Hz sine wave approximation
            // phase increment = 440 * 65536 / sample_rate
            int32_t phase_inc = (440 * 65536) / current_sample_rate;
            audio_phase += phase_inc;

            // Generate sine using lookup or approximation
            // Simple triangle wave for testing
            int16_t sample;
            uint16_t ph = (uint16_t)(audio_phase >> 8);
            if (ph < 32768)
            {
                sample = (int16_t)(ph - 16384);
            }
            else
            {
                sample = (int16_t)(49152 - ph);
            }
            sample = sample >> 2;  // Reduce volume

            // Stereo
            *buf++ = sample;  // Left
            *buf++ = sample;  // Right
        }
        tud_audio_write((uint8_t *)audio_buffer, samples_per_frame * 2 * sizeof(int16_t));
    }
    else if (current_resolution == 24)
    {
        int32_t *buf = audio_buffer;
        for (uint32_t i = 0; i < samples_per_frame; i++)
        {
            int32_t phase_inc = (440 * 65536) / current_sample_rate;
            audio_phase += phase_inc;

            int32_t sample;
            uint16_t ph = (uint16_t)(audio_phase >> 8);
            if (ph < 32768)
            {
                sample = (int32_t)((ph - 16384) << 8);
            }
            else
            {
                sample = (int32_t)((49152 - ph) << 8);
            }
            sample = sample >> 2;

            // Stereo (24-bit in 32-bit container)
            *buf++ = sample << 8;  // Left
            *buf++ = sample << 8;  // Right
        }
        tud_audio_write((uint8_t *)audio_buffer, samples_per_frame * 2 * sizeof(int32_t));
    }
}

//--------------------------------------------------------------------+
// Getters for audio state
//--------------------------------------------------------------------+
uint32_t USB_Audio_GetSampleRate(void)
{
    return current_sample_rate;
}

uint8_t USB_Audio_GetResolution(void)
{
    return current_resolution;
}

bool USB_Audio_IsMuted(uint8_t channel)
{
    if (channel > CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX) return true;
    return mute[channel] != 0;
}

int16_t USB_Audio_GetVolume(uint8_t channel)
{
    if (channel > CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX) return -12800;
    return volume[channel];
}
