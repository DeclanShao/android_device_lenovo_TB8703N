/*
   Copyright (c) 2016, The CyanogenMod Project
   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions are
   met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.
   THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
   WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
   MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
   ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
   BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
   SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
   BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
   WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
   OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
   IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>

#include <string>

#include <android-base/properties.h>

#include "vendor_init.h"
#include "property_service.h"
#include "log/log.h"

#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

using android::base::GetProperty;

#define PROP_BOOT_BASEBAND "ro.boot.baseband"

// From the TB-8703F ROW and TB-8703N PRC factory build.prop files.
#define FINGERPRINT_TB8703F \
    "Lenovo/TB-8703F/TB-8703F:6.0.1/MMB29M/TB-8703F_USR_S035_180326_Q1241_ROW:user/release-keys"
#define FINGERPRINT_TB8703N \
    "Lenovo/TB-8703N/TB-8703N:6.0.1/MMB29M/TB-8703N_USR_S007_180128_Q1241_PRC:user/release-keys"

void property_override(char const prop[], char const value[], bool add = true)
{
    auto pi = (prop_info *) __system_property_find(prop);

    if (pi != nullptr) {
        __system_property_update(pi, value, strlen(value));
    } else if (add) {
        __system_property_add(prop, strlen(prop), value, strlen(value));
    }
}

void property_override_dual(char const system_prop[], char const vendor_prop[],
                            const char value[])
{
    property_override(system_prop, value);
    property_override(vendor_prop, value);
}

void set_avoid_gfxaccel_config()
{
    struct sysinfo sys;

    sysinfo(&sys);

    if (sys.totalram <= 3072ull * 1024 * 1024) {
        // Reduce memory footprint
        property_override("ro.config.avoid_gfx_accel", "true");
    }
}

static void set_device_properties()
{
    std::string baseband = GetProperty(PROP_BOOT_BASEBAND, "");

    if (baseband == "apq") {
        // TB-8703F, APQ8053 (Wi-Fi only)
        property_override("ro.soc.model", "APQ8053");
        property_override("ro.build.description", "msm8953_64-user 6.0.1 MMB29M 65 release-keys");
        property_override("ro.product.name", "TB-8703F");
        property_override_dual("ro.product.device", "ro.vendor.product.device", "TB-8703F");
        property_override_dual("ro.product.model", "ro.vendor.product.model", "Lenovo TB-8703F");
        property_override_dual("ro.system.build.fingerprint", "ro.vendor.build.fingerprint",
                               FINGERPRINT_TB8703F);
        property_override("ro.build.fingerprint", FINGERPRINT_TB8703F);
        property_override("ro.product.ota.model", "LenovoTB-8703F_ROW");
    } else if (baseband == "msm") {
        // TB-8703N, MSM8953 (LTE, PRC). Same hardware as the TB-8703X ROW unit.
        property_override("ro.soc.model", "MSM8953");
        property_override("ro.build.description", "msm8953_64-user 6.0.1 MMB29M 58 release-keys");
        property_override("ro.build.display.id", "TB-8703N_S000007_180128_PRC");
        property_override("ro.build.version.incremental", "TB-8703N_S000007_180128_PRC");
        property_override("ro.product.name", "TB-8703N");
        property_override_dual("ro.product.device", "ro.vendor.product.device", "TB-8703N");
        property_override_dual("ro.product.model", "ro.vendor.product.model", "Lenovo TB-8703N");
        property_override_dual("ro.system.build.fingerprint", "ro.vendor.build.fingerprint",
                               FINGERPRINT_TB8703N);
        property_override("ro.build.fingerprint", FINGERPRINT_TB8703N);
        property_override("ro.product.ota.model", "LenovoTB-8703N-HBJ");
    }
}

void vendor_load_properties()
{
    set_avoid_gfxaccel_config();
    set_device_properties();

    // Single microphone on both variants, so no fluence processing. The names
    // are the vendor-prefixed ones the msm8953 audio HAL reads on this branch.
    property_override("ro.vendor.audio.sdk.fluencetype", "none");
    property_override("persist.vendor.audio.fluence.speaker", "true");
}
