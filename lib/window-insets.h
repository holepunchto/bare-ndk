#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

// Each `WindowInsets.Type` is a static method, so the masks are read once when
// the addon loads.
static int32_t
bare_ndk__window_insets_type(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/view/WindowInsets$Type">(jni, bare_ndk__class<"android/view/WindowInsets$Type">(jni));

  return type.get_static_method<int32_t()>(name)();
}

static void
bare_ndk_window_insets_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("windowInsetsGetInsets", bare_ndk__method<"android/view/WindowInsets", "getInsets", java_object_t<"android/graphics/Insets">(int32_t)>)

  BARE_NDK_CONSTANT("WINDOW_INSETS_TYPE_SYSTEM_BARS", bare_ndk__window_insets_type("systemBars"))
  BARE_NDK_CONSTANT("WINDOW_INSETS_TYPE_DISPLAY_CUTOUT", bare_ndk__window_insets_type("displayCutout"))
  BARE_NDK_CONSTANT("WINDOW_INSETS_TYPE_IME", bare_ndk__window_insets_type("ime"))
}
