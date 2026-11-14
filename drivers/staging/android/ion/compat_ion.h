/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2013 Google, Inc.
 */

#ifndef _LINUX_COMPAT_ION_H
#define _LINUX_COMPAT_ION_H

#if IS_ENABLED(CONFIG_COMPAT) && IS_ENABLED(CONFIG_ION_LEGACY)

long compat_ion_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);

#endif
#endif /* _LINUX_COMPAT_ION_H */
