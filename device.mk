#
# Copyright (C) 2017-2021 The LineageOS Project
#
# SPDX-License-Identifier: Apache-2.0
#

# Inherit from msm8953-common
$(call inherit-product, device/lenovo/msm8953-common/msm8953.mk)

# Get tablet dalvik parameters
$(call inherit-product,frameworks/native/build/tablet-10in-xhdpi-2048-dalvik-heap.mk)

# Overlay
DEVICE_PACKAGE_OVERLAYS += \
    $(LOCAL_PATH)/overlay \
    $(LOCAL_PATH)/overlay-lineage

# Resource overlays
PRODUCT_PACKAGES += \
    TB8703NWifiOverlay

# Screen density
PRODUCT_AAPT_CONFIG := normal
PRODUCT_AAPT_PREF_CONFIG := xhdpi

# Boot animation
TARGET_SCREEN_HEIGHT := 1920
TARGET_SCREEN_WIDTH := 1200

# Init
$(call soong_config_set,libinit,vendor_init_lib,//$(LOCAL_PATH)/init:libinit_tb8703)

# Soong namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(LOCAL_PATH)

# Audio
# Only the files that describe this board's wiring live here, everything
# else (effects, tuning mixer, sound trigger) is shared with the
# common tree. The speakers are driven through an external PA (Ext Spk Switch)
# and the headphone jack through its own PA (HS PA Open), which no other
# msm8953 device in the common tree has, and the acdb calibration ids in the
# platform info belong to that same wiring.
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/audio/audio_platform_info_intcodec.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_platform_info_intcodec.xml \
    $(LOCAL_PATH)/configs/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration.xml \
    $(LOCAL_PATH)/configs/audio/mixer_paths_mtp.xml:$(TARGET_COPY_OUT_VENDOR)/etc/mixer_paths_mtp.xml

# Camera
PRODUCT_PACKAGES += \
    camera.msm8953 

# Camera shim
PRODUCT_PACKAGES += \
    libcamshim \
    libshims_camera

# Variant firmware
# The Adreno zap shader differs between the APQ8053 (TB-8703F) and the
# MSM8953 (TB-8703X/N) boards and is signed for its SoC. Both sets ship
# under /vendor/firmware/variant/, and this script promotes the right one
# at install time based on the baseband the bootloader reports.
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/move_files.sh:install/bin/move_files.sh

# Inherit the proprietary files
$(call inherit-product, vendor/lenovo/TB8703N/TB8703N-vendor.mk)
