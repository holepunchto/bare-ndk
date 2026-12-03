#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>
#include <variant>

#include "bridging.h"

// `append` takes a `CharSequence`, so both a string and another builder can be
// passed.
static void
bare_ndk_spannable_string_builder_append(js_env_t *env, java_object_t<"android/text/SpannableStringBuilder"> builder, std::variant<std::string, java_object_t<"java/lang/CharSequence">> text) {
  using char_sequence_t = java_object_t<"java/lang/CharSequence">;

  auto append = builder.get_class().get_method<java_object_t<"android/text/SpannableStringBuilder">(char_sequence_t)>("append");

  if (auto string = std::get_if<std::string>(&text)) append(builder, bare_ndk__char_sequence(*string));
  else append(builder, std::get<char_sequence_t>(text));
}

static void
bare_ndk_spannable_string_builder_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("spannableStringBuilderInit", bare_ndk__constructor<"android/text/SpannableStringBuilder", void()>)
  BARE_NDK_EXPORT("spannableStringBuilderAppend", bare_ndk_spannable_string_builder_append)
  BARE_NDK_EXPORT("spannableStringBuilderSetSpan", bare_ndk__method<"android/text/SpannableStringBuilder", "setSpan", void(java_object_t<"java/lang/Object">, int32_t, int32_t, int32_t)>)
}
