#!/usr/bin/env -S PYTHONPATH=../../../tools/extract-utils python3
#
# SPDX-FileCopyrightText: 2024 The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

from extract_utils.fixups_blob import (
    blob_fixup,
    blob_fixups_user_type,
)
from extract_utils.main import (
    ExtractUtils,
    ExtractUtilsModule,
)

namespace_imports = [
    'device/lenovo/TB8703N',
    'device/lenovo/msm8953-common',
    'vendor/lenovo/msm8953-common',
    'hardware/qcom-caf/msm8953',
    'vendor/qcom/opensource/dataservices',
    'vendor/qcom/opensource/commonsys/display',
    'vendor/qcom/opensource/display',
]

blob_fixups: blob_fixups_user_type = {
    # Camera
    #
    # The QCamera2 blobs come from the 6.0.1 factory image and still use the
    # pre-treble paths and library names.
    (
        'vendor/lib/libmmcamera2_cpp_module.so',
        'vendor/lib/libmmcamera2_dcrf.so',
        'vendor/lib/libmmcamera2_iface_modules.so',
        'vendor/lib/libmmcamera2_imglib_modules.so',
        'vendor/lib/libmmcamera2_mct.so',
        'vendor/lib/libmmcamera2_pproc_modules.so',
        'vendor/lib/libmmcamera2_stats_algorithm.so',
        'vendor/lib/libmmcamera_imglib.so',
        'vendor/lib/libmmcamera_pdaf.so',
        'vendor/lib/libmmcamera_pdafcamif.so',
        'vendor/lib/libmmcamera_tintless_algo.so',
        'vendor/lib/libmmcamera_tintless_bg_pca_algo.so',
    ): blob_fixup()
        .binary_regex_replace(b'/data/misc/camera/', b'/data/vendor/qcam/'),
    'vendor/lib/libmmcamera2_sensor_modules.so': blob_fixup()
        .binary_regex_replace(b'/system/etc/camera', b'/vendor/etc/camera')
        .binary_regex_replace(b'/data/misc/camera/', b'/data/vendor/qcam/'),
    'vendor/lib/libmmcamera_dbg.so': blob_fixup()
        .binary_regex_replace(b'persist.camera.debug.logfile', b'persist.vendor.camera.dbglog')
        .binary_regex_replace(b'/data/misc/camera/', b'/data/vendor/qcam/'),
    'vendor/lib/libmmcamera2_stats_modules.so': blob_fixup()
        .binary_regex_replace(b'/data/misc/camera/', b'/data/vendor/qcam/')
        .replace_needed('libandroid.so', 'libcamshim.so')
        .remove_needed('libgui.so'),
    'vendor/bin/mm-qcamera-daemon': blob_fixup()
        .add_needed('libshims_camera.so')
        .binary_regex_replace(b'/data/misc/camera/', b'/data/vendor/qcam/'),
    # Legacy libstdc++
    #
    # These 32-bit blobs still link against libstdc++.so, which has not been
    # part of the platform since Android 8; use the vendor compat copy built
    # by bionic instead.
    (
        'vendor/lib/libchromaflash.so',
        'vendor/lib/libmmcamera_hdr_gb_lib.so',
        'vendor/lib/liboptizoom.so',
        'vendor/lib/libseemore.so',
        'vendor/lib/libtrueportrait.so',
        'vendor/lib/libubifocus.so',
        'vendor/lib/libts_detected_face_hal.so',
        'vendor/lib/libts_face_beautify_hal.so',
    ): blob_fixup()
        .replace_needed('libstdc++.so', 'libstdc++_vendor.so'),
}  # fmt: skip

module = ExtractUtilsModule(
    'TB8703N',
    'lenovo',
    blob_fixups=blob_fixups,
    namespace_imports=namespace_imports,
)

if __name__ == '__main__':
    utils = ExtractUtils.device_with_common(
        module,
        'msm8953-common',
        module.vendor,
    )
    utils.run()
