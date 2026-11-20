/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
/*
 * Copyright (c) 2019-2021, The Linux Foundation. All rights reserved.
 */
#ifndef _MSM_ION_IDS_H
#define _MSM_ION_IDS_H

#define ION_BIT(nr) (1U << (nr))

/**
 * These are the only ids that should be used for Ion heap ids.
 * The ids listed are the order in which allocation will be attempted
 * if specified. Don't swap the order of heap ids unless you know what
 * you are doing!
 * Id's are spaced by purpose to allow new Id's to be inserted in-between (for
 * possible fallbacks)
 */

/*
 * msm8953: heap ids use the msm-4.19 numbering (CP_MM 8, SECURE 9,
 * SECURE_DISPLAY 10, SPSS 13, SECURE_CARVEOUT 14, QSECOM_TA 19, CAMERA 20,
 * ADSP 22, SYSTEM 25, USER_CONTIG 26, QSECOM 27, AUDIO 28) because the
 * userspace (libQSEEComAPI, gralloc, ...) is built against 4.19 headers and
 * passes those ids in the ION heap mask. Heaps that 4.19 did not define use
 * otherwise unused bits.
 */
/* ION_BIT(0) is reserved for the generic system heap. */
#define ION_QSECOM_TA_HEAP_ID		ION_BIT(19)
#define ION_CAMERA_HEAP_ID		ION_BIT(20)
#define ION_DISPLAY_HEAP_ID		ION_BIT(3)
#define ION_ADSP_HEAP_ID		ION_BIT(22)
#define ION_AUDIO_ML_HEAP_ID		ION_BIT(5)
#define ION_USER_CONTIG_HEAP_ID		ION_BIT(26)
#define ION_QSECOM_HEAP_ID		ION_BIT(27)
#define ION_AUDIO_HEAP_ID		ION_BIT(28)
#define ION_CP_MM_HEAP_ID		ION_BIT(8)
#define ION_SECURE_HEAP_ID		ION_BIT(9)
#define ION_SECURE_DISPLAY_HEAP_ID	ION_BIT(10)
#define ION_SPSS_HEAP_ID		ION_BIT(13)
#define ION_SECURE_CARVEOUT_HEAP_ID	ION_BIT(14)
#define ION_TUI_CARVEOUT_HEAP_ID	ION_BIT(16)
#define ION_AUDIO_CARVEOUT_HEAP_ID	ION_BIT(17)
#define ION_SYSTEM_HEAP_ID		ION_BIT(25)
#define ION_HEAP_ID_RESERVED		ION_BIT(31)

#endif /* _MSM_ION_IDS_H */
