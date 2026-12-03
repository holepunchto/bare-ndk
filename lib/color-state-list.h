#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_color_state_list_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("colorStateListValueOf", bare_ndk__static_method<"android/content/res/ColorStateList", "valueOf", java_object_t<"android/content/res/ColorStateList">(int32_t)>)
  BARE_NDK_EXPORT("colorStateListGetDefaultColor", bare_ndk__method<"android/content/res/ColorStateList", "getDefaultColor", int32_t()>)
}
