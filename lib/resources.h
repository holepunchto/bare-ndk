#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_resources_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("resourcesGetDisplayMetrics", bare_ndk__method<"android/content/res/Resources", "getDisplayMetrics", java_object_t<"android/util/DisplayMetrics">()>)
  BARE_NDK_EXPORT("resourcesGetConfiguration", bare_ndk__method<"android/content/res/Resources", "getConfiguration", java_object_t<"android/content/res/Configuration">()>)
}
