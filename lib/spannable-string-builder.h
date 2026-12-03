#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "bridging.h"

static void
bare_ndk_spannable_string_builder_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("spannableStringBuilderInit", bare_ndk__constructor<"android/text/SpannableStringBuilder", void()>)
  BARE_NDK_EXPORT("spannableStringBuilderAppend", bare_ndk__method<"android/text/SpannableStringBuilder", "append", java_object_t<"android/text/SpannableStringBuilder">(java_object_t<"java/lang/CharSequence">)>)
  BARE_NDK_EXPORT("spannableStringBuilderSetSpan", bare_ndk__method<"android/text/SpannableStringBuilder", "setSpan", void(java_object_t<"java/lang/Object">, int32_t, int32_t, int32_t)>)
}
