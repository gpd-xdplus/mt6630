/* The MT6397 RTC_GPIO 32 kHz output feeds the combo chip's sleep clock.
 * The vendor power-off path gates it, so it must be re-armed every boot. */
#ifndef XD612_COMPAT_MTK_RTC_H
#define XD612_COMPAT_MTK_RTC_H
#include <linux/types.h>
enum rtc_gpio_user_t { RTC_GPIO_USER_WIFI = 8, RTC_GPIO_USER_GPS, RTC_GPIO_USER_BT, RTC_GPIO_USER_FM, RTC_GPIO_USER_PMIC };
void rtc_gpio_enable_32k(enum rtc_gpio_user_t user);
void rtc_gpio_disable_32k(enum rtc_gpio_user_t user);
bool rtc_gpio_32k_status(void);
#endif
