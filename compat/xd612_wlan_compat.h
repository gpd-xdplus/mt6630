/* Force-included for the wlan half: cfg80211 interfaces as the 3.18 driver
 * used them, bridged to 6.12. */
#ifndef XD612_WLAN_COMPAT_H
#define XD612_WLAN_COMPAT_H
#include <net/cfg80211.h>

/* compat/linux/wakelock.h provides the API that CONFIG_ANDROID used to gate. */
#define CFG_ENABLE_WAKE_LOCK	1

extern bool xd_wlan_trace;
#define xd_trace(fmt, ...) do { if (xd_wlan_trace) pr_info(fmt, ##__VA_ARGS__); } while (0)

static inline void xd_cfg80211_scan_done(struct cfg80211_scan_request *req, bool aborted)
{
	struct cfg80211_scan_info info = { .aborted = aborted };

	cfg80211_scan_done(req, &info);
}

#define STATION_INFO_TX_BITRATE		BIT_ULL(NL80211_STA_INFO_TX_BITRATE)
#define STATION_INFO_SIGNAL		BIT_ULL(NL80211_STA_INFO_SIGNAL)
#define STATION_INFO_RX_PACKETS		BIT_ULL(NL80211_STA_INFO_RX_PACKETS)
#define STATION_INFO_TX_PACKETS		BIT_ULL(NL80211_STA_INFO_TX_PACKETS)
#define STATION_INFO_TX_FAILED		BIT_ULL(NL80211_STA_INFO_TX_FAILED)
#define STATION_INFO_INACTIVE_TIME	BIT_ULL(NL80211_STA_INFO_INACTIVE_TIME)
/* assoc_req_ies no longer has a filled bit; the pointer alone says it. */
#define STATION_INFO_ASSOC_REQ_IES	0
#endif
