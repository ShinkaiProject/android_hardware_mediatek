//
// SPDX-FileCopyrightText: 2022 The Android Open Source Project
// SPDX-FileCopyrightText: The LineageOS Project
// SPDX-License-Identifier: Apache-2.0
//

#include <android-base/logging.h>
#include <unistd.h>

#include "MtkBootRegionControl.h"
#include "emmc-bootpart.h"
#include "ufs-bsg.h"

namespace aidl::android::hardware::boot {

bool MtkBootRegionControl::DetectBootDevice(int max_attempts) {
    for (int attempt = 0; attempt < max_attempts; ++attempt) {
        if (access(UFS_BSG0_DEV, F_OK) == 0) {
            mSetBootPartCb = ufs_set_boot_part;
            return true;
        }
        if (access(MMCBLK0_DEV, F_OK) == 0) {
            mSetBootPartCb = emmc_set_boot_part;
            return true;
        }
        if (attempt + 1 < max_attempts) {
            usleep(100000);
        }
    }
    return false;
}

MtkBootRegionControl::MtkBootRegionControl() {
    if (!DetectBootDevice(50)) {
        LOG(ERROR) << "Did not find UFS or eMMC boot region device during init; "
                      "deferring probe to SetActiveBootSlot";
    }
}

bool MtkBootRegionControl::SetActiveBootSlot(int32_t in_slot) {
    if (!mSetBootPartCb && !DetectBootDevice(50)) {
        LOG(ERROR) << "Did not find UFS or eMMC device for SetActiveBootSlot";
        return false;
    }
    return mSetBootPartCb(in_slot) == 0;
}

}  // namespace aidl::android::hardware::boot
