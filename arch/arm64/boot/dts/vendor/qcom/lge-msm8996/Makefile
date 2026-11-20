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

# Build only the 4.19 bring-up DT for now.  The imported 4.4 vendor DTs in
# the same directory stay as the reference source and are not built.
DTS_FILES := msm8996-h1_global-4.19
dtb-y += $(addsuffix .dtb,$(DTS_FILES))

DTB_LIST := $(dtb-y)

always := $(addprefix ../,$(DTB_LIST))

$(obj)/../%.dtb: $(src)/$(DTS_TARGET)/%.dts FORCE
	$(call if_changed_dep,dtc)

clean-files := *.dtb
