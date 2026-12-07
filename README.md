# MT6630 driver for Linux 6.12

MediaTek's MT6630 connectivity driver (Wi-Fi, Bluetooth, the WMT/STP core that boots the combo chip), ported from the vendor 3.18 BSP kernel to mainline Linux 6.12 for the GPD XD+ (MT8176). It builds as two out-of-tree modules:

| Module | What |
|---|---|
| `mtk_wmt.ko` | WMT/STP core: powers and boots the combo chip over SDIO, loads its ROM patches, Bluetooth character device |
| `wlan_gen3.ko` | Wi-Fi (cfg80211), with the Android vendor commands, PNO, firmware roaming and WPA3-SAE |

This is the driver the [GPD XD+ LineageOS port](https://github.com/gpd-xdplus/gpd-xdplus-customrom) ships. The kernel it runs on is [`gpd-xdplus/linux-6.12`](https://github.com/gpd-xdplus/linux-6.12).

## Building

Against a configured and built 6.12 tree:

```sh
make -C <linux-6.12> M=$PWD ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- modules
```

Rebuild both modules whenever the kernel's configuration or compiler changes.

## Runtime requirements

- **Device tree:** one `mediatek,connectivity-combo` node: `combo-pmu-en-gpios`, `combo-rst-gpios`, `wifi-eint-gpios` with its interrupt, `mediatek,sdio-host` (the SDIO controller the chip sits on) and `clocks` (the chip's 32 kHz sleep clock, from the PMIC RTC). The GPD XD+ device tree in `gpd-xdplus/linux-6.12` (`mt8173-gpd-xdplus.dts`) is the reference.
- **Firmware** in `/vendor/firmware`: `WIFI_RAM_CODE_MT6630`, `mt6630_patch_e3_0_hdr.bin` and `mt6630_patch_e3_1_hdr.bin`. These are MediaTek binaries for the connectivity co-processor and are not part of this repository.
- Load `mtk_wmt.ko` first; it turns the chip on and `wlan_gen3.ko` then brings up `wlan0`.

## Licence

GPL-2.0, as MediaTek released the original driver; see `COPYING`. Files added by the port carry SPDX identifiers.
