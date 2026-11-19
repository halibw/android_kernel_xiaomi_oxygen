// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2020, The Linux Foundation. All rights reserved.
 */

#include <linux/export.h>
#include <linux/leds-qpnp-flash.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/string.h>

struct flash_prepare_data {
	struct list_head list;
	struct device *dev;
	int (*prepare)(struct led_classdev *led, int options, int *max_current);
};

static LIST_HEAD(flash_prepare_devices);
static DEFINE_MUTEX(flash_prepare_lock);

int qpnp_flash_register_led_prepare(struct device *dev,
		int (*prepare)(struct led_classdev *, int, int *))
{
	struct flash_prepare_data *flash;

	flash = devm_kzalloc(dev, sizeof(*flash), GFP_KERNEL);
	if (!flash)
		return -ENOMEM;

	flash->dev = dev;
	flash->prepare = prepare;
	mutex_lock(&flash_prepare_lock);
	list_add(&flash->list, &flash_prepare_devices);
	mutex_unlock(&flash_prepare_lock);
	return 0;
}
EXPORT_SYMBOL_GPL(qpnp_flash_register_led_prepare);

void qpnp_flash_unregister_led_prepare(struct device *dev)
{
	struct flash_prepare_data *flash;

	mutex_lock(&flash_prepare_lock);
	list_for_each_entry(flash, &flash_prepare_devices, list) {
		if (flash->dev == dev) {
			list_del(&flash->list);
			break;
		}
	}
	mutex_unlock(&flash_prepare_lock);
}
EXPORT_SYMBOL_GPL(qpnp_flash_unregister_led_prepare);

int qpnp_flash_led_prepare(struct led_trigger *trig, int options,
			   int *max_current)
{
	struct led_classdev *led, *target = NULL;
	struct device *parent = NULL;
	struct flash_prepare_data *flash;
	int rc = -ENODEV;

	if (!trig)
		return -EINVAL;

	/* Keep the provider registered until its callback returns. */
	mutex_lock(&flash_prepare_lock);
	read_lock(&trig->leddev_list_lock);
	list_for_each_entry(led, &trig->led_cdevs, trig_list) {
		if (led->default_trigger &&
		    !strcmp(led->default_trigger, trig->name)) {
			target = led;
			parent = led->dev->parent;
			break;
		}
	}
	read_unlock(&trig->leddev_list_lock);

	list_for_each_entry(flash, &flash_prepare_devices, list) {
		if (flash->dev == parent) {
			rc = flash->prepare(target, options, max_current);
			break;
		}
	}
	mutex_unlock(&flash_prepare_lock);
	return rc;
}
EXPORT_SYMBOL(qpnp_flash_led_prepare);
