#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>
#include <variant>

#include "bridging.h"

// A `TypedValue` with what the attribute resolved to, or `null` if it did not.
static java_object_t<"android/util/TypedValue">
bare_ndk_theme_resolve_attribute(js_env_t *env, java_object_t<"android/content/res/Resources$Theme"> theme, std::variant<std::string, int32_t> attribute, bool resolve_refs) {
  auto value = bare_ndk__type<"android/util/TypedValue">()();

  auto resolve = theme.get_class().get_method<bool(int32_t, java_object_t<"android/util/TypedValue">, bool)>("resolveAttribute");

  if (resolve(theme, bare_ndk__resource<"android/R$attr">(attribute), value, resolve_refs)) return value;

  return java_object_t<"android/util/TypedValue">(bare_jni_env(), nullptr);
}

static void
bare_ndk_theme_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("themeRebase", bare_ndk__method<"android/content/res/Resources$Theme", "rebase", void()>)
  BARE_NDK_EXPORT("themeResolveAttribute", bare_ndk_theme_resolve_attribute)
}
