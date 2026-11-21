// SPDX-License-Identifier: GPL-2.0-only
/*
 * LG MSM8996 early boot markers.
 *
 * The H850 has no accessible serial console during bring-up, so paint a
 * colour band in the bootloader's continuous-splash framebuffer at key
 * initcall stages.  The number of bands visible on screen tells us how far
 * the kernel got:
 *
 *   band 0 red      early_initcall
 *   band 1 green    postcore_initcall
 *   band 2 blue     subsys_initcall
 *   band 3 white    device_initcall
 *   band 4 magenta  late_initcall
 *
 * This is bring-up scaffolding and is not needed once a console works.
 */
#include <linux/init.h>
#include <linux/io.h>
#include <linux/kernel.h>

#define LGE_SPLASH_PHYS		0x83401000
#define LGE_SPLASH_SIZE		0x400000
#define LGE_PANEL_WIDTH		1440
#define LGE_BAND_HEIGHT		48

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

static int __init lge_marker_early(void)
{
	lge_paint_band(0, 0x00ff0000);
	return 0;
}
early_initcall(lge_marker_early);

static int __init lge_marker_postcore(void)
{
	lge_paint_band(1, 0x0000ff00);
	return 0;
}
postcore_initcall(lge_marker_postcore);

static int __init lge_marker_subsys(void)
{
	lge_paint_band(2, 0x000000ff);
	return 0;
}
subsys_initcall(lge_marker_subsys);

static int __init lge_marker_device(void)
{
	lge_paint_band(3, 0x00ffffff);
	return 0;
}
device_initcall(lge_marker_device);

static int __init lge_marker_late(void)
{
	lge_paint_band(4, 0x00ff00ff);
	return 0;
}
late_initcall(lge_marker_late);
