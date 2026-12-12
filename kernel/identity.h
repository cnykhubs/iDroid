// SPDX-License-Identifier: GPL-3.0-or-later

// Which device the firmware in the root is for: what sysctl and the framebuffer report.
// fwprep writes it beside the IOKit registry (/System/Library/Caches/idroid/identity, lines
// of key=value) from the device tree and the root's SystemVersion.plist; a root without
// the file is the phone's (iPhone14,7 on iOS 18.6.2), as every root was before there was one.
#pragma once
#include <cstdint>

namespace idroid::identity {

struct Identity {
  char machine[32] = "iPhone14,7";      // hw.machine, hw.product
  char board[32] = "D27AP";             // hw.model, hw.target
  char target_type[32] = "D27";         // hw.targettype
  char hostname[32] = "iPhone";
  char os_build[32] = "22G100";         // kern.osversion
  char os_version[32] = "18.6.2";       // kern.osproductversion
  // The stamp 22G100's kernelcache carries (a panic log of an iPhone 14 on it).
  char kern_version[192] =
      "Darwin Kernel Version 24.6.0: Tue Jul 15 21:54:59 PDT 2025; root:xnu-11417.140.69~16/RELEASE_ARM64_T8110";
  uint32_t panel_width = 1170, panel_height = 2532, panel_ppi = 460;
};

// Read once a process, from the root set at start.
const Identity& get();
// Whether the root is a phone's (the firmware iDroid was made for).
bool phone();

}  // namespace idroid::identity
