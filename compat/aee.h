/* SPDX-License-Identifier: GPL-2.0 */
/* AEE (MTK exception engine) is not on mainline: reports become warnings. */
#ifndef XD612_COMPAT_AEE_H
#define XD612_COMPAT_AEE_H
#include <linux/printk.h>
#define DB_OPT_DEFAULT		0
#define DB_OPT_FTRACE		0
#define DB_OPT_NE_JBT_TRACES	0
#define DB_OPT_WCN_ISSUE_INFO	0
#define aee_kernel_warning(mod, ...) pr_warn("AEE warning from %s\n", mod)
#define aee_kernel_warning_api(file, line, db, mod, ...) \
	pr_warn("AEE warning from %s (%s:%d)\n", mod, file, line)
#define aee_kernel_dal_show(msg) pr_warn("AEE: %s", msg)
#endif
