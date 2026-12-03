#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "bridging.h"

static void
bare_ndk_typeface_exports(js_env_t *env, js_object_t exports) {
  using typeface_t = java_object_t<"android/graphics/Typeface">;

  BARE_NDK_EXPORT("typefaceCreate", bare_ndk__static_method<"android/graphics/Typeface", "create", java_object_t<"android/graphics/Typeface">(std::optional<std::string>, int32_t)>)
  BARE_NDK_EXPORT("typefaceCreateFromTypeface", bare_ndk__static_method<"android/graphics/Typeface", "create", java_object_t<"android/graphics/Typeface">(typeface_t, int32_t)>)
  BARE_NDK_EXPORT("typefaceCreateFromTypefaceWithWeight", bare_ndk__static_method<"android/graphics/Typeface", "create", java_object_t<"android/graphics/Typeface">(typeface_t, int32_t, bool)>)
}
