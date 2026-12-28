// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2015-2018, The Linux Foundation. All rights reserved.
 */

#include <linux/kernel.h>
#include <linux/dma-mapping.h>
#include <linux/overflow.h>
#include <asm/cacheflush.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <linux/of.h>
#include <soc/qcom/scm.h>
#include <soc/qcom/msm_tz_smmu.h>

static const char * const device_id_mappings[] = {
	[TZ_DEVICE_VIDEO] = "VIDEO",
	[TZ_DEVICE_MDSS] = "MDSS",
	[TZ_DEVICE_LPASS] = "LPASS",
	[TZ_DEVICE_MDSS_BOOT] = "MDSS_BOOT",
	[TZ_DEVICE_USB1_HS] = "USB1_HS",
	[TZ_DEVICE_OCMEM] = "OCMEM",
	[TZ_DEVICE_LPASS_CORE] = "LPASS_CORE",
	[TZ_DEVICE_VPU] = "VPU",
	[TZ_DEVICE_COPSS_SMMU] = "COPSS_SMMU",
	[TZ_DEVICE_USB3_0] = "USB3_0",
	[TZ_DEVICE_USB3_1] = "USB3_1",
	[TZ_DEVICE_PCIE_0] = "PCIE_0",
	[TZ_DEVICE_PCIE_1] = "PCIE_1",
	[TZ_DEVICE_BCSS] = "BCSS",
	[TZ_DEVICE_VCAP] = "VCAP",
	[TZ_DEVICE_PCIE20] = "PCIE20",
	[TZ_DEVICE_IPA] = "IPA",
	[TZ_DEVICE_APPS] = "APPS",
	[TZ_DEVICE_GPU] = "GPU",
	[TZ_DEVICE_UFS] = "UFS",
	[TZ_DEVICE_ICE] = "ICE",
	[TZ_DEVICE_ROT] = "ROT",
	[TZ_DEVICE_VFE] = "VFE",
	[TZ_DEVICE_ANOC0] = "ANOC0",
	[TZ_DEVICE_ANOC1] = "ANOC1",
	[TZ_DEVICE_ANOC2] = "ANOC2",
	[TZ_DEVICE_CPP] = "CPP",
	[TZ_DEVICE_JPEG] = "JPEG",
};

#define MAX_DEVICE_ID_NAME_LEN 20

#define TZ_SMMU_PREPARE_ATOS_ID 0x21
#define TZ_SMMU_ATOS_START 1
#define TZ_SMMU_ATOS_END 0

#define SMMU_CHANGE_PAGETABLE_FORMAT    0X01

enum tz_smmu_device_id msm_dev_to_device_id(struct device *dev)
{
	const char *device_id;
	enum tz_smmu_device_id iter;

	if (of_property_read_string(dev->of_node, "qcom,tz-device-id",
					    &device_id)) {
		dev_err(dev, "no qcom,device-id property\n");
		return TZ_DEVICE_MAX;
	}

	for (iter = TZ_DEVICE_START; iter < TZ_DEVICE_MAX; iter++)
		if (!strcmp(device_id_mappings[iter], device_id))
			return iter;

	return TZ_DEVICE_MAX;
}

static int __msm_tz_smmu_atos(struct device *dev, int cb_num, int operation)
{
	int ret;
	struct scm_desc desc = {0};
	enum tz_smmu_device_id devid = msm_dev_to_device_id(dev);

	if (devid == TZ_DEVICE_MAX)
		return -ENODEV;

	desc.args[0] = devid;
	desc.args[1] = cb_num;
	desc.args[2] = operation;
	desc.arginfo = SCM_ARGS(3, SCM_VAL, SCM_VAL, SCM_VAL);

	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_MP, TZ_SMMU_PREPARE_ATOS_ID),
			&desc);
	if (ret)
		pr_info("%s: TZ SMMU ATOS %s failed, ret = %d\n",
			__func__,
			operation == TZ_SMMU_ATOS_START ? "start" : "end",
			ret);
	return ret;
}

int msm_tz_smmu_atos_start(struct device *dev, int cb_num)
{
	return __msm_tz_smmu_atos(dev, cb_num, TZ_SMMU_ATOS_START);
}

int msm_tz_smmu_atos_end(struct device *dev, int cb_num)
{
	return __msm_tz_smmu_atos(dev, cb_num, TZ_SMMU_ATOS_END);
}

int msm_tz_set_cb_format(enum tz_smmu_device_id sec_id, int cbndx)
{
	struct scm_desc desc = {0};
	int ret = 0;

	desc.args[0] = sec_id;
	desc.args[1] = cbndx;
	desc.args[2] = 1;	/* Enable */
	desc.arginfo = SCM_ARGS(3, SCM_VAL, SCM_VAL, SCM_VAL);

	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_SMMU_PROGRAM,
			SMMU_CHANGE_PAGETABLE_FORMAT), &desc);

	if (ret) {
		return ret;
	}

	return 0;
}

/* MSM8953 firmware owns the stream mappings and secure page tables. */
#define IOMMU_SECURE_PTBL_SIZE		0x03
#define IOMMU_SECURE_PTBL_INIT		0x04
#define IOMMU_SECURE_MAP2_FLAT		0x12
#define IOMMU_SECURE_UNMAP2_FLAT	0x13
#define IOMMU_TLBINVAL_FLAG		BIT(0)

static DEFINE_MUTEX(tz_pt_lock);

int msm_tz_smmu_restore(struct device *dev, int cb)
{
	enum tz_smmu_device_id id = msm_dev_to_device_id(dev);
	int ret, status = 0;

	if (id == TZ_DEVICE_MAX)
		return -EINVAL;

	ret = scm_restore_sec_cfg(id, cb, &status);
	return ret ?: (status ? -EIO : 0);
}

/* The firmware shares one allocation across all secure contexts. */
int msm_tz_smmu_init_pt(struct device *dev)
{
	static bool initialized;
	struct scm_desc desc = {};
	dma_addr_t pa;
	void *mem;
	size_t size;
	int ret = 0;

	mutex_lock(&tz_pt_lock);
	if (initialized)
		goto out;

	desc.arginfo = SCM_ARGS(1);
	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_MP, IOMMU_SECURE_PTBL_SIZE), &desc);
	size = desc.ret[0];
	if (ret || desc.ret[1] || !size) {
		ret = ret ?: -EIO;
		goto out;
	}

	mem = dma_alloc_attrs(dev, size, &pa, GFP_KERNEL,
			      DMA_ATTR_NO_KERNEL_MAPPING);
	if (!mem) {
		ret = -ENOMEM;
		goto out;
	}

	desc = (struct scm_desc) {};
	desc.args[0] = pa;
	desc.args[1] = size;
	desc.arginfo = SCM_ARGS(3, SCM_RW, SCM_VAL, SCM_VAL);
	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_MP, IOMMU_SECURE_PTBL_INIT), &desc);
	if (ret || desc.ret[0]) {
		dma_free_attrs(dev, size, mem, pa, DMA_ATTR_NO_KERNEL_MAPPING);
		ret = ret ?: -EIO;
		goto out;
	}
	initialized = true;
out:
	mutex_unlock(&tz_pt_lock);
	return ret;
}

static int msm_tz_map_list(struct device *dev, int cb, unsigned long iova,
			   phys_addr_t *list, unsigned int count, size_t chunk)
{
	struct scm_desc desc = {};
	int ret;

	desc.args[0] = virt_to_phys(list);
	desc.args[1] = count;
	desc.args[2] = chunk;
	desc.args[3] = msm_dev_to_device_id(dev);
	desc.args[4] = cb;
	desc.args[5] = iova;
	desc.args[6] = count * chunk;
	desc.arginfo = SCM_ARGS(8, SCM_RW, SCM_VAL, SCM_VAL, SCM_VAL,
				SCM_VAL, SCM_VAL, SCM_VAL, SCM_VAL);

	dmac_flush_range(list, list + count);
	mutex_lock(&tz_pt_lock);
	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_MP, IOMMU_SECURE_MAP2_FLAT), &desc);
	mutex_unlock(&tz_pt_lock);
	return ret ?: (desc.ret[0] ? -EIO : 0);
}

int msm_tz_smmu_map(struct device *dev, int cb, unsigned long iova,
		    phys_addr_t pa, size_t size)
{
	phys_addr_t *list;
	int ret;

	if (!IS_ALIGNED(iova | pa | size, SZ_1M) || !size)
		return -EINVAL;

	/* SCM needs a physically contiguous list, even for a single extent. */
	list = kmemdup(&pa, sizeof(pa), GFP_KERNEL);
	if (!list)
		return -ENOMEM;

	ret = msm_tz_map_list(dev, cb, iova, list, 1, size);
	kfree(list);
	return ret;
}

size_t msm_tz_smmu_map_sg(struct device *dev, int cb, unsigned long iova,
			  struct scatterlist *sg, unsigned int nents)
{
	struct scatterlist *s;
	unsigned int i, count = 0;
	phys_addr_t *list, pa;
	size_t len = 0, off;
	int ret;

	if (!IS_ALIGNED(iova, SZ_1M))
		return 0;

	/* The DMA layer uses sg_dma_address() for temporary offsets. */
	if (nents == 1) {
		pa = sg_page(sg) ? sg_phys(sg) : sg_dma_address(sg);
		ret = msm_tz_smmu_map(dev, cb, iova, pa, sg->length);
		return ret ? 0 : sg->length;
	}

	for_each_sg(sg, s, nents, i) {
		if (!IS_ALIGNED(s->length, SZ_1M) ||
		    check_add_overflow(len, (size_t)s->length, &len))
			return 0;
	}
	if (!len || len > U32_MAX)
		return 0;

	list = kmalloc_array(len / SZ_1M, sizeof(*list), GFP_KERNEL);
	if (!list)
		return 0;

	for_each_sg(sg, s, nents, i) {
		/* Carveouts may have a DMA address but no backing struct page. */
		pa = sg_page(s) ? sg_phys(s) : sg_dma_address(s);
		if (!IS_ALIGNED(pa, SZ_1M)) {
			kfree(list);
			return 0;
		}
		for (off = 0; off < s->length; off += SZ_1M)
			list[count++] = pa + off;
	}
	ret = msm_tz_map_list(dev, cb, iova, list, count, SZ_1M);
	kfree(list);
	return ret ? 0 : len;
}

size_t msm_tz_smmu_unmap(struct device *dev, int cb, unsigned long iova,
			 size_t size)
{
	struct scm_desc desc = {};
	int ret;

	if (!IS_ALIGNED(iova | size, SZ_1M))
		return 0;

	desc.args[0] = msm_dev_to_device_id(dev);
	desc.args[1] = cb;
	desc.args[2] = iova;
	desc.args[3] = size;
	desc.args[4] = IOMMU_TLBINVAL_FLAG;
	desc.arginfo = SCM_ARGS(5);

	mutex_lock(&tz_pt_lock);
	ret = scm_call2(SCM_SIP_FNID(SCM_SVC_MP, IOMMU_SECURE_UNMAP2_FLAT), &desc);
	mutex_unlock(&tz_pt_lock);
	return ret || desc.ret[0] ? 0 : size;
}
