#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_span_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("underlineSpanInit", bare_ndk__constructor<"android/text/style/UnderlineSpan", void()>)
  BARE_NDK_EXPORT("strikethroughSpanInit", bare_ndk__constructor<"android/text/style/StrikethroughSpan", void()>)
  BARE_NDK_EXPORT("letterSpacingSpanInit", bare_ndk__constructor<"to/holepunch/bare/ndk/LetterSpacingSpan", void(float)>)
  BARE_NDK_EXPORT("foregroundColorSpanInit", bare_ndk__constructor<"android/text/style/ForegroundColorSpan", void(int32_t)>)
  BARE_NDK_EXPORT("absoluteSizeSpanInit", bare_ndk__constructor<"android/text/style/AbsoluteSizeSpan", void(int32_t, bool)>)
  BARE_NDK_EXPORT("typefaceSpanInit", bare_ndk__constructor<"android/text/style/TypefaceSpan", void(java_object_t<"android/graphics/Typeface">)>)
}
