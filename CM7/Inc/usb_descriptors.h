/*
 * usb_descriptors.h - USB Audio Class 2.0 Descriptors for Synthesizer
 */

#ifndef USB_DESCRIPTORS_H_
#define USB_DESCRIPTORS_H_

#include "tusb.h"

// Interface numbers
enum {
  ITF_NUM_AUDIO_CONTROL = 0,
  ITF_NUM_AUDIO_STREAMING_SPK,  // Output from synth (device to host)
  ITF_NUM_TOTAL
};

//--------------------------------------------------------------------+
// UAC2 Entity IDs
//--------------------------------------------------------------------+

#define UAC2_ENTITY_CLOCK               0x04

// Synthesizer audio output path (device -> host, appears as "microphone" to PC)
#define UAC2_ENTITY_SYNTH_INPUT_TERMINAL   0x01
#define UAC2_ENTITY_SYNTH_FEATURE_UNIT     0x02
#define UAC2_ENTITY_SYNTH_OUTPUT_TERMINAL  0x03

//--------------------------------------------------------------------+
// UAC2 Descriptor Length Calculation
//--------------------------------------------------------------------+

#define TUD_AUDIO_SYNTH_DESC_LEN (\
    TUD_AUDIO20_DESC_IAD_LEN\
    + TUD_AUDIO20_DESC_STD_AC_LEN\
    + TUD_AUDIO20_DESC_CS_AC_LEN\
    + TUD_AUDIO20_DESC_CLK_SRC_LEN\
    + TUD_AUDIO20_DESC_INPUT_TERM_LEN\
    + TUD_AUDIO20_DESC_FEATURE_UNIT_LEN(2)\
    + TUD_AUDIO20_DESC_OUTPUT_TERM_LEN\
    + TUD_AUDIO20_DESC_STD_AC_INT_EP_LEN\
    /* Interface 1, Alternate 0 - zero bandwidth */\
    + TUD_AUDIO20_DESC_STD_AS_LEN\
    /* Interface 1, Alternate 1 - 16-bit */\
    + TUD_AUDIO20_DESC_STD_AS_LEN\
    + TUD_AUDIO20_DESC_CS_AS_INT_LEN\
    + TUD_AUDIO20_DESC_TYPE_I_FORMAT_LEN\
    + TUD_AUDIO20_DESC_STD_AS_ISO_EP_LEN\
    + TUD_AUDIO20_DESC_CS_AS_ISO_EP_LEN\
    /* Interface 1, Alternate 2 - 24-bit */\
    + TUD_AUDIO20_DESC_STD_AS_LEN\
    + TUD_AUDIO20_DESC_CS_AS_INT_LEN\
    + TUD_AUDIO20_DESC_TYPE_I_FORMAT_LEN\
    + TUD_AUDIO20_DESC_STD_AS_ISO_EP_LEN\
    + TUD_AUDIO20_DESC_CS_AS_ISO_EP_LEN)

//--------------------------------------------------------------------+
// UAC2 Descriptor Macro for Synthesizer (Output Only)
//--------------------------------------------------------------------+

#define TUD_AUDIO_SYNTH_DESCRIPTOR(_stridx, _epin, _epint) \
    /* Standard Interface Association Descriptor (IAD) */\
    TUD_AUDIO20_DESC_IAD(/*_firstitf*/ ITF_NUM_AUDIO_CONTROL, /*_nitfs*/ ITF_NUM_TOTAL, /*_stridx*/ 0x00),\
    /* Standard AC Interface Descriptor(4.7.1) */\
    TUD_AUDIO20_DESC_STD_AC(/*_itfnum*/ ITF_NUM_AUDIO_CONTROL, /*_nEPs*/ 0x01, /*_stridx*/ _stridx),\
    /* Class-Specific AC Interface Header Descriptor(4.7.2) */\
    TUD_AUDIO20_DESC_CS_AC(/*_bcdADC*/ 0x0200, /*_category*/ AUDIO20_FUNC_PRO_AUDIO, \
        /*_totallen*/ TUD_AUDIO20_DESC_CLK_SRC_LEN + TUD_AUDIO20_DESC_INPUT_TERM_LEN + \
                      TUD_AUDIO20_DESC_FEATURE_UNIT_LEN(2) + TUD_AUDIO20_DESC_OUTPUT_TERM_LEN, \
        /*_ctrl*/ AUDIO20_CS_AS_INTERFACE_CTRL_LATENCY_POS),\
    /* Clock Source Descriptor(4.7.2.1) - Internal programmable clock */\
    TUD_AUDIO20_DESC_CLK_SRC(/*_clkid*/ UAC2_ENTITY_CLOCK, /*_attr*/ AUDIO20_CLOCK_SOURCE_ATT_INT_PRO_CLK, \
        /*_ctrl*/ (AUDIO20_CTRL_RW << AUDIO20_CLOCK_SOURCE_CTRL_CLK_FRQ_POS) | \
                  (AUDIO20_CTRL_R << AUDIO20_CLOCK_SOURCE_CTRL_CLK_VAL_POS), \
        /*_assocTerm*/ 0x00, /*_stridx*/ 0x00),\
    /* Input Terminal Descriptor - Synthesizer internal source */\
    TUD_AUDIO20_DESC_INPUT_TERM(/*_termid*/ UAC2_ENTITY_SYNTH_INPUT_TERMINAL, \
        /*_termtype*/ AUDIO_TERM_TYPE_IN_GENERIC_MIC, /*_assocTerm*/ 0x00, \
        /*_clkid*/ UAC2_ENTITY_CLOCK, /*_nchannelslogical*/ CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX, \
        /*_channelcfg*/ AUDIO20_CHANNEL_CONFIG_FRONT_LEFT | AUDIO20_CHANNEL_CONFIG_FRONT_RIGHT, \
        /*_idxchannelnames*/ 0x00, /*_ctrl*/ 0x0000, /*_stridx*/ 0x00),\
    /* Feature Unit Descriptor - Volume/Mute control */\
    TUD_AUDIO20_DESC_FEATURE_UNIT(/*_unitid*/ UAC2_ENTITY_SYNTH_FEATURE_UNIT, \
        /*_srcid*/ UAC2_ENTITY_SYNTH_INPUT_TERMINAL, /*_stridx*/ 0x00, \
        /*_ctrlch0master*/ (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_MUTE_POS) | \
                           (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_VOLUME_POS), \
        /*_ctrlch1*/ (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_MUTE_POS) | \
                     (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_VOLUME_POS), \
        /*_ctrlch2*/ (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_MUTE_POS) | \
                     (AUDIO20_CTRL_RW << AUDIO20_FEATURE_UNIT_CTRL_VOLUME_POS)),\
    /* Output Terminal Descriptor - USB Streaming output */\
    TUD_AUDIO20_DESC_OUTPUT_TERM(/*_termid*/ UAC2_ENTITY_SYNTH_OUTPUT_TERMINAL, \
        /*_termtype*/ AUDIO_TERM_TYPE_USB_STREAMING, /*_assocTerm*/ 0x00, \
        /*_srcid*/ UAC2_ENTITY_SYNTH_FEATURE_UNIT, /*_clkid*/ UAC2_ENTITY_CLOCK, \
        /*_ctrl*/ 0x0000, /*_stridx*/ 0x00),\
    /* Standard AC Interrupt Endpoint Descriptor */\
    TUD_AUDIO20_DESC_STD_AC_INT_EP(/*_ep*/ _epint, /*_interval*/ 0x01),\
    \
    /* Interface 1, Alternate 0 - zero bandwidth */\
    TUD_AUDIO20_DESC_STD_AS_INT(/*_itfnum*/ ITF_NUM_AUDIO_STREAMING_SPK, /*_altset*/ 0x00, \
        /*_nEPs*/ 0x00, /*_stridx*/ _stridx),\
    \
    /* Interface 1, Alternate 1 - 16-bit 48kHz stereo */\
    TUD_AUDIO20_DESC_STD_AS_INT(/*_itfnum*/ ITF_NUM_AUDIO_STREAMING_SPK, /*_altset*/ 0x01, \
        /*_nEPs*/ 0x01, /*_stridx*/ _stridx),\
    TUD_AUDIO20_DESC_CS_AS_INT(/*_termid*/ UAC2_ENTITY_SYNTH_OUTPUT_TERMINAL, \
        /*_ctrl*/ AUDIO20_CTRL_NONE, /*_formattype*/ AUDIO20_FORMAT_TYPE_I, \
        /*_formats*/ AUDIO20_DATA_FORMAT_TYPE_I_PCM, \
        /*_nchannelsphysical*/ CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX, \
        /*_channelcfg*/ AUDIO20_CHANNEL_CONFIG_FRONT_LEFT | AUDIO20_CHANNEL_CONFIG_FRONT_RIGHT, \
        /*_stridx*/ 0x00),\
    TUD_AUDIO20_DESC_TYPE_I_FORMAT(CFG_TUD_AUDIO_FUNC_1_FORMAT_1_N_BYTES_PER_SAMPLE_TX, \
        CFG_TUD_AUDIO_FUNC_1_FORMAT_1_RESOLUTION_TX),\
    TUD_AUDIO20_DESC_STD_AS_ISO_EP(/*_ep*/ _epin, \
        /*_attr*/ (uint8_t)((uint8_t)TUSB_XFER_ISOCHRONOUS | (uint8_t)TUSB_ISO_EP_ATT_ASYNCHRONOUS | \
                  (uint8_t)TUSB_ISO_EP_ATT_DATA), \
        /*_maxEPsize*/ CFG_TUD_AUDIO20_FUNC_1_FORMAT_1_EP_SZ_IN, /*_interval*/ 0x01),\
    TUD_AUDIO20_DESC_CS_AS_ISO_EP(/*_attr*/ AUDIO20_CS_AS_ISO_DATA_EP_ATT_NON_MAX_PACKETS_OK, \
        /*_ctrl*/ AUDIO20_CTRL_NONE, \
        /*_lockdelayunit*/ AUDIO20_CS_AS_ISO_DATA_EP_LOCK_DELAY_UNIT_UNDEFINED, /*_lockdelay*/ 0x0000),\
    \
    /* Interface 1, Alternate 2 - 24-bit 48kHz stereo */\
    TUD_AUDIO20_DESC_STD_AS_INT(/*_itfnum*/ ITF_NUM_AUDIO_STREAMING_SPK, /*_altset*/ 0x02, \
        /*_nEPs*/ 0x01, /*_stridx*/ _stridx),\
    TUD_AUDIO20_DESC_CS_AS_INT(/*_termid*/ UAC2_ENTITY_SYNTH_OUTPUT_TERMINAL, \
        /*_ctrl*/ AUDIO20_CTRL_NONE, /*_formattype*/ AUDIO20_FORMAT_TYPE_I, \
        /*_formats*/ AUDIO20_DATA_FORMAT_TYPE_I_PCM, \
        /*_nchannelsphysical*/ CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX, \
        /*_channelcfg*/ AUDIO20_CHANNEL_CONFIG_FRONT_LEFT | AUDIO20_CHANNEL_CONFIG_FRONT_RIGHT, \
        /*_stridx*/ 0x00),\
    TUD_AUDIO20_DESC_TYPE_I_FORMAT(CFG_TUD_AUDIO_FUNC_1_FORMAT_2_N_BYTES_PER_SAMPLE_TX, \
        CFG_TUD_AUDIO_FUNC_1_FORMAT_2_RESOLUTION_TX),\
    TUD_AUDIO20_DESC_STD_AS_ISO_EP(/*_ep*/ _epin, \
        /*_attr*/ (uint8_t)((uint8_t)TUSB_XFER_ISOCHRONOUS | (uint8_t)TUSB_ISO_EP_ATT_ASYNCHRONOUS | \
                  (uint8_t)TUSB_ISO_EP_ATT_DATA), \
        /*_maxEPsize*/ CFG_TUD_AUDIO20_FUNC_1_FORMAT_2_EP_SZ_IN, /*_interval*/ 0x01),\
    TUD_AUDIO20_DESC_CS_AS_ISO_EP(/*_attr*/ AUDIO20_CS_AS_ISO_DATA_EP_ATT_NON_MAX_PACKETS_OK, \
        /*_ctrl*/ AUDIO20_CTRL_NONE, \
        /*_lockdelayunit*/ AUDIO20_CS_AS_ISO_DATA_EP_LOCK_DELAY_UNIT_UNDEFINED, /*_lockdelay*/ 0x0000)

#endif /* USB_DESCRIPTORS_H_ */
