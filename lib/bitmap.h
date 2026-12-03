#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "bridging.h"

// A file that is missing or is not an image decodes to `null` instead of
// throwing.
static void
bare_ndk_bitmap_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("bitmapFactoryDecodeFile", bare_ndk__static_method<"android/graphics/BitmapFactory", "decodeFile", java_object_t<"android/graphics/Bitmap">(std::string)>)
  BARE_NDK_EXPORT("bitmapGetWidth", bare_ndk__method<"android/graphics/Bitmap", "getWidth", int32_t()>)
  BARE_NDK_EXPORT("bitmapGetHeight", bare_ndk__method<"android/graphics/Bitmap", "getHeight", int32_t()>)
  BARE_NDK_EXPORT("bitmapGetDensity", bare_ndk__method<"android/graphics/Bitmap", "getDensity", int32_t()>)
  BARE_NDK_EXPORT("bitmapSetDensity", bare_ndk__method<"android/graphics/Bitmap", "setDensity", void(int32_t)>)
}
