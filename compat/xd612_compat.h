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

#define aed_combo_exception(...) pr_err("MT6630: combo exception (AEE not present)\n")
#endif
