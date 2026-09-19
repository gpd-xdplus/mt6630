// SPDX-License-Identifier: GPL-2.0
/* MT6397 RTC_GPIO 32 kHz export, through the PMIC wrapper's regmap. */
#include <linux/delay.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include "mtk_rtc.h"

#define XD_RTC_BASE		0xe000
#define XD_RTC_BBPU		(XD_RTC_BASE + 0x00)
#define XD_RTC_BBPU_CBUSY	BIT(6)
#define XD_RTC_PDN1		(XD_RTC_BASE + 0x2c)
#define XD_RTC_WRTGR		(XD_RTC_BASE + 0x3c)
#define XD_RTC_CON		(XD_RTC_BASE + 0x3e)
#define XD_RTC_CON_F32KOB	BIT(5)	/* 0: RTC_GPIO exports 32K */
#define XD_RTC_GPIO_USER_MASK	(0x1f << 8)

static struct regmap *xd_pmic_regmap(void)
{
	static struct regmap *map;
	struct platform_device *pdev;
	struct device_node *np;

	if (map)
		return map;
	np = of_find_compatible_node(NULL, NULL, "mediatek,mt8173-pwrap");
	if (!np)
		return NULL;
	pdev = of_find_device_by_node(np);
	of_node_put(np);
	if (!pdev)
		return NULL;
	map = dev_get_regmap(&pdev->dev, NULL);
	return map;
}

static void xd_rtc_write_trigger(struct regmap *map)
{
	unsigned int bbpu = 0;
	int i;

	regmap_write(map, XD_RTC_WRTGR, 1);
	for (i = 0; i < 200; i++) {
		regmap_read(map, XD_RTC_BBPU, &bbpu);
		if (!(bbpu & XD_RTC_BBPU_CBUSY))
			return;
		usleep_range(500, 1000);
	}
	pr_warn("xd612: RTC write trigger still busy\n");
}

static void xd_rtc_gpio_32k(enum rtc_gpio_user_t user, bool enable)
{
	struct regmap *map = xd_pmic_regmap();
	unsigned int con = 0, pdn1 = 0;

	if (!map) {
		pr_err("xd612: no PMIC regmap, 32k export left as found\n");
		return;
	}
	if (user < RTC_GPIO_USER_WIFI || user > RTC_GPIO_USER_PMIC)
		return;

	regmap_read(map, XD_RTC_PDN1, &pdn1);
	if (!enable) {
		pdn1 &= ~BIT(user);
		regmap_write(map, XD_RTC_PDN1, pdn1);
		xd_rtc_write_trigger(map);
	}

	regmap_read(map, XD_RTC_CON, &con);
	if (enable)
		con &= ~XD_RTC_CON_F32KOB;
	else if (!(pdn1 & XD_RTC_GPIO_USER_MASK))
		con |= XD_RTC_CON_F32KOB;
	regmap_write(map, XD_RTC_CON, con);
	xd_rtc_write_trigger(map);

	if (enable) {
		pdn1 |= BIT(user);
		regmap_write(map, XD_RTC_PDN1, pdn1);
		xd_rtc_write_trigger(map);
	}

	regmap_read(map, XD_RTC_CON, &con);
	pr_info("xd612: RTC_GPIO 32k user %d enable=%d con=0x%04x pdn1=0x%04x\n",
		user, enable, con, pdn1);
}

void rtc_gpio_enable_32k(enum rtc_gpio_user_t user)
{
	xd_rtc_gpio_32k(user, true);
}

void rtc_gpio_disable_32k(enum rtc_gpio_user_t user)
{
	xd_rtc_gpio_32k(user, false);
}

bool rtc_gpio_32k_status(void)
{
	struct regmap *map = xd_pmic_regmap();
	unsigned int con = XD_RTC_CON_F32KOB;

	if (map)
		regmap_read(map, XD_RTC_CON, &con);
	return !(con & XD_RTC_CON_F32KOB);
}
