# LG Electronics MSM8996 (G5 / H850) device trees.
#
# Only the 4.19 bring-up DT is built for now; the imported 4.4 vendor DTs
# stay in this directory as the reference source and are not built.
#
# Only the H850 board is wired up; the H870/H872/H873 and V20 tree can be
# added here as further MACH configs once the bring-up is stable.

dtb-$(CONFIG_MACH_LGE_H850) += \
	msm8996-h1_global_rev-1.0-4.19.dtb \
	msm8996-h1_global_rev-a-4.19.dtb \
	msm8996-h1_global_rev-b-4.19.dtb \
	msm8996-h1_global_evb-a-4.19.dtb \
	msm8996-h1_global_evb-a_v3.0-4.19.dtb

always := $(dtb-y)
clean-files := *.dtb
