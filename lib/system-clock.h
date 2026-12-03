#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_system_clock_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("systemClockUptimeMillis", bare_ndk__static_method<"android/os/SystemClock", "uptimeMillis", int64_t()>)
}
