/* SPDX-License-Identifier: GPL-2.0 */
/* 6.12 cfg80211_ops signatures over the vendor 3.18 handlers: key ops gained
 * a link id, interface ops lost the flags pointer, frame registration became
 * a bitmap update. Instantiated once per ops table with its handler prefix. */
#ifndef XD612_CFG80211_ADAPT_H
#define XD612_CFG80211_ADAPT_H
#include <linux/ieee80211.h>

#define XD_CFG80211_KEY_ADAPTERS(p)						\
static int xd_##p##add_key(struct wiphy *w, struct net_device *d, int link,	\
	u8 idx, bool pw, const u8 *mac, struct key_params *kp)			\
{ return p##add_key(w, d, idx, pw, mac, kp); }					\
static int xd_##p##get_key(struct wiphy *w, struct net_device *d, int link,	\
	u8 idx, bool pw, const u8 *mac, void *c,				\
	void (*cb)(void *, struct key_params *))				\
{ return p##get_key(w, d, idx, pw, mac, c, cb); }				\
static int xd_##p##del_key(struct wiphy *w, struct net_device *d, int link,	\
	u8 idx, bool pw, const u8 *mac)						\
{ return p##del_key(w, d, idx, pw, mac); }					\
static int xd_##p##set_default_key(struct wiphy *w, struct net_device *d,	\
	int link, u8 idx, bool uc, bool mc)					\
{ return p##set_default_key(w, d, idx, uc, mc); }				\
static int xd_##p##change_iface(struct wiphy *w, struct net_device *d,		\
	enum nl80211_iftype t, struct vif_params *vp)				\
{ u32 flags = 0; return p##change_iface(w, d, t, &flags, vp); }		\
static int xd_##p##del_station(struct wiphy *w, struct net_device *d,		\
	struct station_del_parameters *sp)					\
{ return p##del_station(w, d, sp->mac); }					\
static void xd_##p##update_mgmt_regs(struct wiphy *w, struct wireless_dev *wd,\
	struct mgmt_frame_regs *upd)						\
{										\
	/* AUTH belongs here too: SAE runs in userspace, so dropping its		\
	 * registration silently discards every auth frame the AP sends.	\
	 */									\
	static const u16 st[] = { IEEE80211_STYPE_PROBE_REQ,			\
				  IEEE80211_STYPE_ACTION,			\
				  IEEE80211_STYPE_AUTH };			\
	int i;									\
	for (i = 0; i < ARRAY_SIZE(st); i++)					\
		p##mgmt_frame_register(w, wd, IEEE80211_FTYPE_MGMT | st[i],	\
			!!(upd->interface_stypes & BIT(st[i] >> 4)));		\
}
#endif
