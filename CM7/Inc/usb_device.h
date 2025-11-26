/*
 * usb_device.h - USB Device API for TinyUSB UAC2
 */

#ifndef USB_DEVICE_H_
#define USB_DEVICE_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Initialize USB device
void USB_Device_Init(void);

// Audio task - call periodically to send audio data
void USB_Audio_Task(void);

// Get current audio settings
uint32_t USB_Audio_GetSampleRate(void);
uint8_t USB_Audio_GetResolution(void);
bool USB_Audio_IsMuted(uint8_t channel);
int16_t USB_Audio_GetVolume(uint8_t channel);

#ifdef __cplusplus
}
#endif

#endif /* USB_DEVICE_H_ */
