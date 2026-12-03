#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_window_insets_controller_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("windowInsetsControllerShow", bare_ndk__method<"android/view/WindowInsetsController", "show", void(int32_t)>)
  BARE_NDK_EXPORT("windowInsetsControllerHide", bare_ndk__method<"android/view/WindowInsetsController", "hide", void(int32_t)>)
}
