// SPDX-License-Identifier: GPL-2.0-only
/*
 * Retroid Pocket 4 Pro: the downstream SMI API that mediatek_v2 and mml call,
 * on top of the mainline SMI driver (drivers/memory/mtk-smi.c).
 *
 * With CONFIG_MTK_SMI the declarations in <soc/mediatek/smi.h> are real
 * functions.  The downstream driver (mtk-smi-downstream.c) cannot be built
 * next to mtk-smi.c (both register the mtk-smi-larb/-common drivers), so this
 * file provides the calls instead.  A larb "get" is a runtime-PM reference on
 * the mainline larb device: that powers the larb (and, through its device
 * link, the SMI common) and makes it program its ports' M4U enable bits.
 * Larbs without a bound driver (vendor nodes for engines this kernel does not
 * wire to the M4U) are ignored, as before.
 */

#include <linux/device.h>
#include <linux/export.h>
#include <linux/notifier.h>
#include <linux/pm_runtime.h>
#include <soc/mediatek/smi.h>

int mtk_smi_larb_get(struct device *larbdev)
{
	int ret;

	if (!larbdev || !larbdev->driver)
		return 0;

	ret = pm_runtime_resume_and_get(larbdev);
	if (ret)
		dev_warn_ratelimited(larbdev, "larb get failed: %d\n", ret);
	return ret;
}
EXPORT_SYMBOL_GPL(mtk_smi_larb_get);

void mtk_smi_larb_put(struct device *larbdev)
{
	if (!larbdev || !larbdev->driver)
		return;

	pm_runtime_put_sync(larbdev);
}
EXPORT_SYMBOL_GPL(mtk_smi_larb_put);

void mtk_smi_add_device_link(struct device *dev, struct device *larbdev)
{
	if (!dev || !larbdev || !larbdev->driver)
		return;

	if (!device_link_add(dev, larbdev, DL_FLAG_PM_RUNTIME | DL_FLAG_STATELESS))
		dev_warn(dev, "unable to link to %s\n", dev_name(larbdev));
}
EXPORT_SYMBOL_GPL(mtk_smi_add_device_link);

int mtk_smi_driver_register_notifier(struct notifier_block *nb)
{
	return 0;
}
EXPORT_SYMBOL_GPL(mtk_smi_driver_register_notifier);

int mtk_smi_driver_unregister_notifier(struct notifier_block *nb)
{
	return 0;
}
EXPORT_SYMBOL_GPL(mtk_smi_driver_unregister_notifier);

/* Bandwidth, debug and power-off hooks of the vendor SMI: nothing to do here. */
void mtk_smi_common_bw_set(struct device *dev, const u32 port, const u32 val) { }
EXPORT_SYMBOL_GPL(mtk_smi_common_bw_set);

void mtk_smi_larb_bw_set(struct device *dev, const u32 port, const u32 val) { }
EXPORT_SYMBOL_GPL(mtk_smi_larb_bw_set);

void mtk_smi_init_power_off(void) { }
EXPORT_SYMBOL_GPL(mtk_smi_init_power_off);

void mtk_smi_dump_last_pd(const char *user) { }
EXPORT_SYMBOL_GPL(mtk_smi_dump_last_pd);

s32 smi_sysram_enable(struct device *larbdev, const u32 master_id,
		      const bool enable, const char *user)
{
	return 0;
}
EXPORT_SYMBOL_GPL(smi_sysram_enable);

void mtk_smi_check_comm_ref_cnt(struct device *dev) { }
EXPORT_SYMBOL_GPL(mtk_smi_check_comm_ref_cnt);

void mtk_smi_check_larb_ref_cnt(struct device *dev) { }
EXPORT_SYMBOL_GPL(mtk_smi_check_larb_ref_cnt);

void mtk_smi_larb_clamp(u32 larb_id, bool on) { }
EXPORT_SYMBOL_GPL(mtk_smi_larb_clamp);

int mtk_smi_larb_ultra_dis(struct device *larbdev, bool is_dis)
{
	return 0;
}
EXPORT_SYMBOL_GPL(mtk_smi_larb_ultra_dis);
