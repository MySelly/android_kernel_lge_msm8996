# LG G5 (MSM8996) kernel 4.4 → 4.19 port

Status: bring-up in progress (branch `h850-4.19`).

## Target

| item | value |
|---|---|
| device | LG G5 **H850** (`h1_global`) only, for now |
| Android | LineageOS 22.2 device/HAL stack first |
| kernel | 4.19.325 + CIP, CAF `android13-4.19-sdm660` base |
| base tree | `LineageOS/android_kernel_qcom_sdm660` @ `lineage-20` (4.19.325 + CIP, no vendor device support) |
| old tree | `LineageOS/android_kernel_lge_msm8996` @ lineage-22.2 (4.4.302) |

There is **no public 4.19 Android kernel for MSM8996**, and CAF never shipped a
4.14/4.19 BSP for it (last BSP: 4.4).  This port therefore follows the same
shape as the Sony MSM8998 4.19 work: start from the 4.19 sdm660 tree and
re-create MSM8996 support in it, keeping legacy ABIs (ION, fbdev MDSS,
camera_v2, vidc) so the existing msm8996 CAF HALs keep working.

## Why not a git rebase of the 4.4 branch

The 4.19 sdm660 tree is a separate history from the 4.4 LG tree, and the Sony
msm8998 4.19 tree is a third history (its 4.4 branch is not an ancestor of its
4.19 branch either).  The 4.4 LG tree is kept as the **reference source** for
device content; nothing is merged from it.  The Sony tree is used only as a
methods reference for the type of work involved, not as a base.

## What the 4.19 base already provides for MSM8996

- `drivers/clk/qcom/gcc-msm8996.c`, `mmcc-msm8996.c` (mainline providers,
  `CONFIG_MSM_GCC_8996`, `CONFIG_MSM_MMCC_8996`)
- `drivers/pinctrl/qcom/pinctrl-msm8996.c`
- `drivers/soc/qcom/socinfo.c` — MSM8996/APQ8096 IDs and `early_machine_is_msm8996()`
- `drivers/soc/qcom/smd-rpm.c`, `smem.c`, `smp2p.c`, `glink*`
- `drivers/soc/qcom/msm_bus` (RPM-SMD adhoc fabrics)
- `drivers/phy/qualcomm/phy-qcom-qusb2.c` (8996 tables), `phy-qcom-ufs.c` (8996 QMP)
- `drivers/scsi/ufs/ufs-qcom.c`, `drivers/usb/dwc3*`
- `drivers/sensors/sensors_ssc.c`
- `drivers/video/fbdev/msm` — sdm660/8998 fbdev MDSS with 8996 code paths
- `drivers/gpu/msm` kgsl with A5xx
- `sound/soc/qcom/msm8996.c` (`CONFIG_SND_SOC_MSM8996`) + qdsp6
- `arch/arm64/boot/dts/qcom/msm8996.dtsi` — **mainline 4.19 core SoC DT**
  (cpus/gic/timer/gcc/mmcc/pinctrl/rpm-glink/smem/ufs/usb/i2c/uart).  This is
  the base skeleton for the LG DT; the 4.4 CAF DT is the source for the
  vendor-only nodes and board content.

## What must be ported from the 4.4 tree

| subsystem | 4.4 source | 4.19 target | notes |
|---|---|---|---|
| clocks (CAF providers) | `drivers/clk/msm/gcc-8996*`, `mmcc-8996*`, `cpu-clock-8996`, `gpucc` | `drivers/clk/qcom/` (clk-regmap style) | only if mainline providers miss clocks the CAF consumers need; mainline `gcc/mmcc-8996` may suffice |
| interconnect / bwmon | `drivers/soc/qcom/msm_bus*` + DT `qcom,cpubw`/`memlat` nodes | `msm_bus` vendor bindings | DT must be rewritten to the sdm660 style |
| display | `drivers/video/fbdev/msm` (4.4) | same tree (4.19 sdm660 variant) | LG panel + `lge,*` extensions, DSI V2, DP/HDMI |
| GPU | `drivers/gpu/msm` (A5xx) | kgsl (4.19) | 8996 GPUCC clocks |
| video | `drivers/media/platform/msm/vidc` (legacy) | `vidc_3x` exists but is sdm660 ABI; **legacy `vidc` driver must be ported** | blocks video playback/recording |
| camera | `camera_v2` + ISP/VFE 4.0, `lge_camera` | `camera_v2` (4.19) | ABI work like Sony's "restore legacy camera entity ABI" |
| audio | `msm8996.c` machine driver (CAF 4.4), wcd9335, es9218 | `sound/soc/qcom/msm8996.c` (exists) + qdsp6 | ABI/fe-dai differences; es9218 codec is LG-only |
| touch | `drivers/input/touchscreen/sic` (`touch-sic-lg494x.dtsi`) | new driver port | LG SIC touch |
| Wi-Fi | `drivers/net/wireless/bcmdhd` (LG) | port driver | `CONFIG_BCMDHD`/`BCM43455` |
| sensors | `drivers/sensors/` (SLPI/SSC), LG sensor drivers | `sensors_ssc.c` exists; port LG glue | |
| charger/fuel gauge | `qpnp-smb2`, `qpnp-fg` 8996 variants | same drivers (4.19) | DT adaptation |
| modem/ADSP PIL | `subsystem_restart`, `pil-*` | `remoteproc` 4.19 | |
| ION / dma-heaps | 4.4 `ion` | 4.19 legacy ION ABI | enabled by config; keep for HALs |
| thermal | `msm-tsens`, adc-tm, bcl | 4.19 equivalents | |

## Milestones

- **M0 — tree + build wiring** *(this branch)*
  - 4.19 base imported as `kernel/lge/msm8996`, branch `h850-4.19`
  - `ARCH_MSM8996`, `ARCH_LGE_MSM8996`, `MACH_LGE_H850` Kconfig
  - LG dtb target + `vendor/lge/lge_msm8996_defconfig`
  - 4.4 G5 DT closure imported verbatim into the self-contained
    `vendor/qcom/lge-msm8996/` directory (base SoC + board files, no
    collisions with the sdm660/8998 files)
  - exit: kernel builds on the build server with the LG defconfig (DT not yet
    adapted, so no expectation of boot)
- **M1 — boot to UART**
  - adapt core DT to the 4.19 mainline skeleton; enable gcc/mmcc/pinctrl/rpm,
    UFS, USB, PMIC/regulators; make the h1_global DT compile
  - exit: boot to serial console, ramdisk init runs
- **M2 — display + touch + storage**
  - fbdev MDSS port, LG panel, backlight (WLED), SIC touch, UFS tuning
  - exit: splash/UI renders, touch works
- **M3 — Android boot**
  - ION legacy ABI, kgsl, qseecom, subsystem_restart, adsp/modem PIL, sensors
  - exit: LineageOS 22.2 boots to UI
- **M4 — audio / Wi-Fi / RIL**
  - msm8996 machine driver, wcd9335, es9218, bcmdhd, ipa/glink
  - exit: calls, sound, Wi-Fi
- **M5 — camera / video / power**
  - camera_v2 legacy ABI port, legacy vidc, thermal/fuel gauge tuning
  - exit: feature parity with the 4.4 tree

## Risks / decisions

1. **Clock bindings**: the 4.4 vendor DT uses CAF IDs (`msm-clocks-8996.h`);
   4.19 providers use mainline IDs (`qcom,gcc-msm8996.h`).  Plan: use the
   mainline providers and rewrite DT clock references.  Fall back to porting
   the CAF providers (as the Sony work did for 8998) only for clocks the
   mainline drivers do not expose.
2. **CAF node binding drift** (bus, smmu, gdsc, mdss): use
   `vendor/qcom/msm8998.dtsi` + `sdm660*.dtsi` in the same tree as the
   reference for each node's 4.19 shape.
3. **HAL ABI**: the LOS 22.2 msm8996 HALs are 4.4-era; do not modernize
   driver ABIs (ION, fbdev, camera entity model) during the port.
4. **No local build here**: the WSL box lacks clang/flex/bison/dtc.  Builds are
   done on the separate build server; this tree is what gets synced there.

## Working tree layout

```
/home/yusuf/LGG5H850-4.19/kernel/lge/msm8996   # 4.19 tree, branch h850-4.19
/home/yusuf/LGG5H850/kernel/lge/msm8996        # 4.4 reference (read-only)
```

Imported DT file list: `/home/yusuf/LGG5H850-4.19/imported-g5-dts.txt`.
