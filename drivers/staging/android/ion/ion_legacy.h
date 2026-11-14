/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Legacy (pre-4.12, "v1") ION ABI, ported from msm-4.19 commit
 * "ion: Add compatibility with legacy Ion v1 ABI". Vendor blobs built
 * with an old libion (e.g. libQSEEComAPI used by gatekeeper/keymaster)
 * still issue these ioctls.
 */
#ifndef _ION_LEGACY_H
#define _ION_LEGACY_H

#ifdef CONFIG_ION_LEGACY

#include <linux/types.h>
#include <uapi/linux/ion.h>

typedef int ion_user_handle_t;

/**
 * struct ion_old_allocation_data - metadata passed from legacy (pre-4.12)
 *				    userspace for allocations
 * @len:		size of the allocation
 * @align:		required alignment of the allocation
 * @heap_id_mask:	mask of heap ids to allocate from
 * @flags:		flags passed to heap
 * @handle:		populated with a cookie to refer to this allocation
 */
struct ion_old_allocation_data {
	size_t len;
	size_t align;
	unsigned int heap_id_mask;
	unsigned int flags;
	ion_user_handle_t handle;
};

/**
 * struct ion_fd_data - metadata passed to/from userspace for a handle/fd pair
 * @handle:	a handle
 * @fd:		a file descriptor representing that handle
 */
struct ion_fd_data {
	ion_user_handle_t handle;
	int fd;
};

/**
 * struct ion_handle_data - a handle passed to/from the kernel
 * @handle:	a handle
 */
struct ion_handle_data {
	ion_user_handle_t handle;
};

/* Legacy handles are dma-buf fds, so these map 1:1 onto the new ABI. */
#define ION_OLD_IOC_ALLOC	_IOWR(ION_IOC_MAGIC, 0, \
				      struct ion_old_allocation_data)
#define ION_IOC_FREE		_IOWR(ION_IOC_MAGIC, 1, struct ion_handle_data)
#define ION_IOC_MAP		_IOWR(ION_IOC_MAGIC, 2, struct ion_fd_data)
#define ION_IOC_SHARE		_IOWR(ION_IOC_MAGIC, 4, struct ion_fd_data)
#define ION_IOC_IMPORT		_IOWR(ION_IOC_MAGIC, 5, struct ion_fd_data)

#endif /* CONFIG_ION_LEGACY */

#endif /* _ION_LEGACY_H */
