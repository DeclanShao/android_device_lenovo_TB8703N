#
# Copyright (C) 2017-2021 The LineageOS Project
#
# SPDX-License-Identifier: Apache-2.0
#

# Inherit from common msm8953-common
include device/lenovo/msm8953-common/BoardConfigCommon.mk

DEVICE_PATH := device/lenovo/TB8703N

# Display
# 8" 1920x1200 panel, 283 ppi -> xhdpi bucket (320), sw600dp
TARGET_SCREEN_DENSITY := 320

# Asserts
TARGET_OTA_ASSERT_DEVICE := TB-8703X,TB-8703F,TB-8703R,TB-8703N,TB8703X,TB8703F,TB8703N,TB8703R

# Kernel
TARGET_KERNEL_CONFIG := vendor/tb8703_defconfig

# Inherit the proprietary files
include vendor/lenovo/TB8703N/BoardConfigVendor.mk
