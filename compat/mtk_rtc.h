/* The MT6397 RTC keeps its 32 kHz output running across boots on this board;
 * the combo chip enumerates without it being re-armed. */
#ifndef XD612_COMPAT_MTK_RTC_H
#define XD612_COMPAT_MTK_RTC_H
#include <linux/types.h>
enum rtc_gpio_user_t { RTC_GPIO_USER_WIFI = 8, RTC_GPIO_USER_GPS, RTC_GPIO_USER_BT, RTC_GPIO_USER_FM, RTC_GPIO_USER_PMIC };
static inline void rtc_gpio_enable_32k(enum rtc_gpio_user_t user) { }
static inline void rtc_gpio_disable_32k(enum rtc_gpio_user_t user) { }
static inline bool rtc_gpio_32k_status(void) { return true; }
#endif
