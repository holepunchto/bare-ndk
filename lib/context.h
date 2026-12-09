#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>
#include <variant>

#include "bridging.h"

static void
bare_ndk_context_set_theme(js_env_t *env, java_object_t<"android/content/Context"> context, std::variant<std::string, int32_t> style) {
  context.get_class().get_method<void(int32_t)>("setTheme")(context, bare_ndk__resource<"android/R$style">(style));
}

static void
bare_ndk_context_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("contextGetResources", bare_ndk__method<"android/content/Context", "getResources", java_object_t<"android/content/res/Resources">()>)
  BARE_NDK_EXPORT("contextGetTheme", bare_ndk__method<"android/content/Context", "getTheme", java_object_t<"android/content/res/Resources$Theme">()>)
  BARE_NDK_EXPORT("contextSetTheme", bare_ndk_context_set_theme)
  BARE_NDK_EXPORT("contextGetFilesDir", bare_ndk__method<"android/content/Context", "getFilesDir", java_object_t<"java/io/File">()>)
}
