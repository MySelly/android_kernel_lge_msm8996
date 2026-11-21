// SPDX-License-Identifier: GPL-2.0-only
/*
 * LG MSM8996 early boot markers and boot-stage probe.
 *
 * The H850 has no accessible serial console during bring-up.  Two debug
 * aids are provided, both controlled from the kernel command line:
 *
 *   lge.probe=offN   power the device off (PSCI) when boot stage N is
 *                    reached, so a hang can be bisected without a console:
 *                      0 - __setup() time (earliest C code)
 *                      1 - early_initcall
 *                      2 - postcore_initcall
 *                      3 - subsys_initcall
 *                      4 - device_initcall
 *                      5 - late_initcall
 *
 *   lge.marker=1     paint colour bands into the bootloader's continuous
 *                    splash framebuffer at the initcall stages:
 *                      band 0 red, 1 green, 2 blue, 3 white, 4 magenta
 *
 * Bring-up scaffolding only.
 */
#include <linux/arm-smccc.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/string.h>

#define LGE_SPLASH_PHYS		0x83401000
#define LGE_SPLASH_SIZE		0x400000
#define LGE_PANEL_WIDTH		1440
#define LGE_BAND_HEIGHT		48

static int lge_probe_stage = -1;
static int lge_panic_stage = -1;
static bool lge_markers;

static void lge_poweroff(void)
{
	struct arm_smccc_res res;

	/* PSCI SYSTEM_OFF, then SYSTEM_RESET as a fallback. */
	arm_smccc_smc(0x84000008, 0, 0, 0, 0, 0, 0, 0, &res);
	arm_smccc_smc(0x84000009, 0, 0, 0, 0, 0, 0, 0, &res);
}

/* Called from init/main.c: rootfs mounted, userspace /init is next. */
void lge_boot_probe_now(int stage)
{
	if (lge_probe_stage == stage)
		lge_poweroff();
	if (lge_panic_stage == stage)
		panic("LGE bring-up probe at stage %d", stage);
}

static void lge_paint_band(int band, u32 colour)
{
	void __iomem *fb;
	u32 __iomem *p;
	int i;

	fb = ioremap(LGE_SPLASH_PHYS, LGE_SPLASH_SIZE);
	if (!fb)
		return;

	p = (u32 __iomem *)fb + band * LGE_BAND_HEIGHT * LGE_PANEL_WIDTH;
	for (i = 0; i < LGE_BAND_HEIGHT * LGE_PANEL_WIDTH; i++)
		writel(colour, p + i);

	iounmap(fb);
}

static int __init lge_probe_setup(char *str){
	if (!strncmp(str, "off", 3))
		lge_probe_stage = simple_strtol(str + 3, NULL, 10);
	else if (!strncmp(str, "panic", 5))
		lge_panic_stage = simple_strtol(str + 5, NULL, 10);
	else if (!strcmp(str, "marker"))
		lge_markers = true;

	if (lge_probe_stage == 0)
		lge_poweroff();

	return 1;
}
__setup("lge.probe=", lge_probe_setup);

static void lge_stage(int stage, int band, u32 colour)
{
	if (lge_markers)
		lge_paint_band(band, colour);
	if (lge_probe_stage == stage)
		lge_poweroff();
	if (lge_panic_stage == stage)
		panic("LGE bring-up probe at stage %d", stage);
}

static int __init lge_marker_early(void)
{
	lge_stage(1, 0, 0x00ff0000);
	return 0;
}
early_initcall(lge_marker_early);

static int __init lge_marker_postcore(void)
{
	lge_stage(2, 1, 0x0000ff00);
	return 0;
}
postcore_initcall(lge_marker_postcore);

static int __init lge_marker_subsys(void)
{
	lge_stage(3, 2, 0x000000ff);
	return 0;
}
subsys_initcall(lge_marker_subsys);

static int __init lge_marker_device(void)
{
	lge_stage(4, 3, 0x00ffffff);
	return 0;
}
device_initcall(lge_marker_device);

static int __init lge_marker_late(void)
{
	lge_stage(5, 4, 0x00ff00ff);
	return 0;
}
late_initcall(lge_marker_late);
