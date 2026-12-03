#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_ui_mode_manager_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("uiModeManagerInit", bare_ndk__system_service<"android/app/UiModeManager", "uimode">)
  BARE_NDK_EXPORT("uiModeManagerSetApplicationNightMode", bare_ndk__method<"android/app/UiModeManager", "setApplicationNightMode", void(int32_t)>)
}
