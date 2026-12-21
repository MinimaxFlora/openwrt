// SPDX-License-Identifier: GPL-2.0-only
/* NETGEAR GS316EP and GS316EPP PoE supply */

#include <linux/err.h>
#include <linux/module.h>
#include <linux/nvmem-consumer.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/slab.h>
#include <linux/string.h>

/*
 * Either board name occurs on both models. The ASCII project flag
 * identifies the factory configuration, not a replacement AC adapter.
 * These are MCU supply settings before subtracting the guard band.
 */
static int gs316ep_supply_mw(struct device *dev)
{
	static const char board[] = "GS316EP_RTL8380_BOARD";
	static const char rev_d[] = "GS316EP_RTL8380_8218D";
	struct nvmem_cell *cell;
	size_t len;
	bool known;
	char *id;
	u8 flag;
	int ret;

	ret = nvmem_cell_read_u8(dev, "prjflag", &flag);
	if (ret)
		return ret;

	cell = nvmem_cell_get(dev, "boardmodel");
	if (IS_ERR(cell))
		return PTR_ERR(cell);

	id = nvmem_cell_read(cell, &len);
	nvmem_cell_put(cell);
	if (IS_ERR(id))
		return PTR_ERR(id);

	/* The U-Boot environment layout returns bytes without a NUL. */
	known = (len == sizeof(board) - 1 && !memcmp(id, board, len)) ||
		(len == sizeof(rev_d) - 1 && !memcmp(id, rev_d, len));
	kfree(id);
	if (!known)
		return -EINVAL;

	switch (flag) {
	case '0':
		return 181000;
	case '1':
		return 231000;
	default:
		return -EINVAL;
	}
}

static const struct regulator_ops gs316ep_ops = {};

static const struct regulator_desc gs316ep_desc = {
	.name = "gs316ep-vmain",
	.type = REGULATOR_VOLTAGE,
	.owner = THIS_MODULE,
	.ops = &gs316ep_ops,
	.fixed_uV = 54000000,
	.n_voltages = 1,
};

static int gs316ep_regulator_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct regulator_config cfg = { .dev = dev, .of_node = dev->of_node };
	struct regulator_init_data *init;
	struct regulator_dev *rdev;
	int mw;

	mw = gs316ep_supply_mw(dev);
	if (mw == -EPROBE_DEFER)
		return dev_err_probe(dev, mw, "waiting for board data\n");

	init = of_get_regulator_init_data(dev, dev->of_node, &gs316ep_desc);
	if (!init)
		return -EINVAL;

	/*
	 * Keep the provider available on unknown boards. An unspecified
	 * budget makes the PSE leave the MCU settings alone and still
	 * allows port control. Never fall back to a static budget.
	 */
	if (mw < 0) {
		dev_warn(dev, "unknown PoE supply, leaving budget unspecified: %d\n", mw);
		mw = 0;
	}
	init->constraints.pw_budget_mW = mw;
	cfg.init_data = init;
	rdev = devm_regulator_register(dev, &gs316ep_desc, &cfg);
	if (IS_ERR(rdev))
		return dev_err_probe(dev, PTR_ERR(rdev), "failed to register PoE supply\n");

	return 0;
}

static const struct of_device_id gs316ep_regulator_match[] = {
	{ .compatible = "netgear,gs316ep-poe-supply" },
	{}
};
MODULE_DEVICE_TABLE(of, gs316ep_regulator_match);

static struct platform_driver gs316ep_regulator_driver = {
	.probe = gs316ep_regulator_probe,
	.driver = {
		.name = "gs316ep-regulator",
		.of_match_table = gs316ep_regulator_match,
	},
};
module_platform_driver(gs316ep_regulator_driver);

MODULE_DESCRIPTION("NETGEAR GS316EP and GS316EPP PoE supply");
MODULE_LICENSE("GPL");
