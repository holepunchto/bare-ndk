#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static int32_t
bare_ndk__ui_mode_manager_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/app/UiModeManager">(jni, bare_ndk__class<"android/app/UiModeManager">(jni));

  return type.get_static_field<int32_t>(name).get();
}

static void
bare_ndk_ui_mode_manager_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("uiModeManagerInit", bare_ndk__system_service<"android/app/UiModeManager", "uimode">)
  BARE_NDK_EXPORT("uiModeManagerSetApplicationNightMode", bare_ndk__method<"android/app/UiModeManager", "setApplicationNightMode", void(int32_t)>)

  BARE_NDK_CONSTANT("UI_MODE_MANAGER_MODE_NIGHT_AUTO", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_AUTO"))
  BARE_NDK_CONSTANT("UI_MODE_MANAGER_MODE_NIGHT_CUSTOM", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_CUSTOM"))
  BARE_NDK_CONSTANT("UI_MODE_MANAGER_MODE_NIGHT_NO", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_NO"))
  BARE_NDK_CONSTANT("UI_MODE_MANAGER_MODE_NIGHT_YES", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_YES"))
}
