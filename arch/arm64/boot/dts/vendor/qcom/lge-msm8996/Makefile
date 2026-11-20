# LG Electronics MSM8996 (G5 / H850) device trees.
#
# The sources live under g5/h1_global/ and the built dtbs are written into
# the parent directory, where arch/arm64/boot/Makefile picks them up via
# DTB_OBJS (Image.gz-dtb).
#
# Only the H850 board is wired up for now; the H870/H872/H873 and V20 tree
# can be added here as further MACH configs once the bring-up is stable.

ifeq ($(CONFIG_MACH_LGE_H850),y)
DTS_TARGET := g5/h1_global
endif

ALL_DTS := $(notdir $(wildcard $(srctree)/$(src)/$(DTS_TARGET)/*.dts))
dtb-y += $(patsubst %.dts,%.dtb,$(ALL_DTS))

DTB_LIST := $(dtb-y)

always := $(addprefix ../,$(DTB_LIST))

$(obj)/../%.dtb: $(src)/$(DTS_TARGET)/%.dts FORCE
	$(call if_changed_dep,dtc)

clean-files := *.dtb
