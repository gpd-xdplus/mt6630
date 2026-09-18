// SPDX-License-Identifier: GPL-2.0
/* Module entry for the wifi half: the vendor built it in and called these
 * from its connectivity init, in this order. */
#include <linux/module.h>

int mtk_wcn_wmt_wifi_init(void);
void mtk_wcn_wmt_wifi_exit(void);
int mtk_wcn_wlan_gen3_init(void);
void mtk_wcn_wlan_gen3_exit(void);

static int __init xd612_wlan_init(void)
{
	int ret = mtk_wcn_wmt_wifi_init();

	if (ret)
		return ret;
	ret = mtk_wcn_wlan_gen3_init();
	if (ret)
		mtk_wcn_wmt_wifi_exit();
	return ret;
}

static void __exit xd612_wlan_exit(void)
{
	mtk_wcn_wlan_gen3_exit();
	mtk_wcn_wmt_wifi_exit();
}

module_init(xd612_wlan_init);
module_exit(xd612_wlan_exit);
MODULE_LICENSE("GPL");
