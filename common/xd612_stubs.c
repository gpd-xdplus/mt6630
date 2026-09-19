// SPDX-License-Identifier: GPL-2.0
/* Connectivity functions this build leaves out: GPS, FM, UART transport. */
#include "bluetooth_drv_init.h"
#include "gps_drv_init.h"
#include "fm_drv_init.h"
#include "common_drv_init.h"

extern int mtk_wcn_stpbt_drv_init(void);

int do_bluetooth_drv_init(int chip_id) { return mtk_wcn_stpbt_drv_init(); }
int do_gps_drv_init(int chip_id) { return 0; }
int do_fm_drv_init(int chip_id) { return 0; }
int mtk_wcn_stp_uart_drv_init(void) { return 0; }

/* SoC-connsys only (wmt_ic_soc); the MT6630 never reaches it. */
int wmt_set_pmic_voltage(unsigned int level) { return 0; }
