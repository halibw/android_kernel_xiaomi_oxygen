/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (c) 2018, 2020-2021, The Linux Foundation. All rights reserved.
 */

#define CONFIG_PINCTRL_WCD 1
#define CONFIG_AUDIO_EXT_CLK 1
#define CONFIG_SND_SOC_WCD9XXX_V2 1
/* #undef CONFIG_SND_SOC_WCD_CPE (oxygen: no ext codec on 5.4) */
/* #undef CONFIG_SND_SOC_CPE (oxygen: no ext codec on 5.4) */
#define CONFIG_SND_SOC_WCD_MBHC 1
/* #undef CONFIG_SND_SOC_WSA881X (oxygen: no ext codec on 5.4) */
#define CONFIG_SND_SOC_WSA881X_ANALOG 1
/* #undef CONFIG_SND_SOC_WCD9335 (oxygen: no ext codec on 5.4) */
#define CONFIG_MSM_QDSP6V2_CODECS 1
#define CONFIG_MSM_ULTRASOUND 1
#define CONFIG_MSM_QDSP6_APRV2_RPMSG 1
#define CONFIG_MSM_ADSP_LOADER 1
/* #undef CONFIG_REGMAP_SWR (oxygen: no ext codec on 5.4) */
#define CONFIG_MSM_QDSP6_SSR 1
#define CONFIG_MSM_QDSP6_NOTIFIER 1
#define CONFIG_SND_SOC_MSM_HOSTLESS_PCM 1
#define CONFIG_SND_SOC_MSM_QDSP6V2_INTF 1
#define CONFIG_SND_SOC_SDM450 1
/* #undef CONFIG_SND_SOC_EXT_CODEC_SDM450 (oxygen: no ext codec on 5.4) */
/* #undef CONFIG_SOUNDWIRE (oxygen: no ext codec on 5.4) */
/* #undef CONFIG_SOUNDWIRE_WCD_CTRL (oxygen: no ext codec on 5.4) */
#define CONFIG_SND_SOC_WCD_MBHC_LEGACY 1
#define CONFIG_SND_SOC_QDSP6V2 1
#define CONFIG_QTI_PP 1
#define CONFIG_QTI_PP_AUDIOSPHERE 1
#define CONFIG_SND_HWDEP_ROUTING 1
#define CONFIG_DTS_EAGLE 1
#define CONFIG_DOLBY_DS2 1
#define CONFIG_DOLBY_LICENSE 1
#define CONFIG_DTS_SRS_TM 1
#define CONFIG_WCD9XXX_CODEC_CORE 1
#define CONFIG_MSM_CDC_PINCTRL 1
#define CONFIG_SND_SOC_MSM_STUB 1
/* #undef CONFIG_SND_SOC_EXT_CODEC (oxygen: no ext codec on 5.4) */
#define CONFIG_SND_SOC_INT_CODEC 1
#define CONFIG_SND_SOC_SDM660_CDC 1
#define CONFIG_SND_SOC_ANALOG_CDC 1
#define CONFIG_SND_SOC_DIGITAL_CDC_LEGACY 1
/* #undef CONFIG_SND_SOC_MSM_HDMI_CODEC_RX (oxygen: no ext codec on 5.4) */
#define CONFIG_COMMON_CLK 1
/* #undef CONFIG_WCD_DSP_GLINK (oxygen: no ext codec on 5.4) */
/* #undef CONFIG_AVTIMER_LEGACY (oxygen: msm camera ISP not on 5.4) */
#define CONFIG_TDM_DISABLE 1
#define CONFIG_AUXPCM_DISABLE 1
#define CONFIG_CDC_DMA_DISABLE 1
#define CONFIG_SND_SOC_TAS2560_STEREO 1

#define CONFIG_TAS2560_REGMAP_STEREO 1
#define CONFIG_TAS2560_CODEC_STEREO 1
#define CONFIG_TAS2560_MISC_STEREO 1

#define CONFIG_SMART_AMP 1
