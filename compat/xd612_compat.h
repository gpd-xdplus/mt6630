/* SPDX-License-Identifier: GPL-2.0 */
/* Force-included: 3.18 interfaces that mainline removed, re-provided on
 * current primitives. Only additions live here; changed signatures are
 * fixed at the call sites. */
#ifndef XD612_COMPAT_H
#define XD612_COMPAT_H
#include <linux/types.h>
#include <linux/time64.h>
#include <linux/timekeeping.h>
#include <linux/printk.h>

struct timeval {
	long tv_sec;
	long tv_usec;
};

static inline void do_gettimeofday(struct timeval *tv)
{
	struct timespec64 ts;

	ktime_get_real_ts64(&ts);
	tv->tv_sec = ts.tv_sec;
	tv->tv_usec = ts.tv_nsec / NSEC_PER_USEC;
}

#include <linux/sched/clock.h>
#include <linux/sched/debug.h>
#include <linux/string.h>

/* cfg80211 renamed its band enum to the nl80211 one. */
#define ieee80211_band		nl80211_band
#define IEEE80211_BAND_2GHZ	NL80211_BAND_2GHZ
#define IEEE80211_BAND_5GHZ	NL80211_BAND_5GHZ
#define IEEE80211_BAND_60GHZ	NL80211_BAND_60GHZ
#define IEEE80211_NUM_BANDS	NUM_NL80211_BANDS
#define strnicmp		strncasecmp

#include <linux/pinctrl/consumer.h>

/* The DT carries no combo pin states: every select is optional. */
static inline int xd_pinctrl_select(struct pinctrl *p, struct pinctrl_state *st)
{
	return (p && !IS_ERR(p) && st && !IS_ERR(st)) ? pinctrl_select_state(p, st) : 0;
}

#define aed_combo_exception(...) pr_err("MT6630: combo exception (AEE not present)\n")
#endif
