#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>
#include <utility>
#include <variant>

#include "bridging.h"

using bare_ndk_text_view_t = java_object_t<"android/widget/TextView">;

// A `String` is returned as a string, and styled text as a tag along with
// whether it is a builder, which is what an `EditText` keeps.
static std::variant<std::string, std::pair<java_object_t<"java/lang/CharSequence">, bool>>
bare_ndk_text_view_get_text(js_env_t *env, bare_ndk_text_view_t view) {
  JNIEnv *jni = bare_jni_env();

  auto text = view.get_class().get_method<java_object_t<"java/lang/CharSequence">()>("getText")(view);

  bool is_builder = jni->IsInstanceOf(text, bare_ndk__class<"android/text/SpannableStringBuilder">(jni));

  if (is_builder || jni->IsInstanceOf(text, bare_ndk__class<"android/text/SpannedString">(jni))) {
    return std::pair(text, is_builder);
  }

  return text.get_class().get_method<std::string()>("toString")(text);
}

// `setText` takes a `CharSequence`, so both a string and a builder can be
// passed.
static void
bare_ndk_text_view_set_text(js_env_t *env, bare_ndk_text_view_t view, std::optional<std::variant<std::string, java_object_t<"java/lang/CharSequence">>> text) {
  using char_sequence_t = java_object_t<"java/lang/CharSequence">;

  char_sequence_t value;

  if (text) {
    if (auto string = std::get_if<std::string>(&*text)) value = bare_ndk__char_sequence(*string);
    else value = std::get<java_object_t<"java/lang/CharSequence">>(*text);
  }

  view.get_class().get_method<void(char_sequence_t)>("setText")(view, value);
}

static std::optional<std::string>
bare_ndk_text_view_get_ellipsize(js_env_t *env, bare_ndk_text_view_t view) {
  auto truncation = view.get_class().get_method<java_object_t<"android/text/TextUtils$TruncateAt">()>("getEllipsize")(view);

  if (static_cast<jobject>(truncation) == nullptr) return std::nullopt;

  return bare_ndk__enum_name(truncation);
}

static void
bare_ndk_text_view_set_ellipsize(js_env_t *env, bare_ndk_text_view_t view, std::optional<std::string> name) {
  java_object_t<"android/text/TextUtils$TruncateAt"> truncation;

  if (name) truncation = bare_ndk__enum<"android/text/TextUtils$TruncateAt">(*name);

  view.get_class().get_method<void(java_object_t<"android/text/TextUtils$TruncateAt">)>("setEllipsize")(view, truncation);
}

static std::optional<std::string>
bare_ndk_text_view_get_hint(js_env_t *env, bare_ndk_text_view_t view) {
  auto hint = view.get_class().get_method<java_object_t<"java/lang/CharSequence">()>("getHint")(view);

  if (static_cast<jobject>(hint) == nullptr) return std::nullopt;

  return hint.get_class().get_method<std::string()>("toString")(hint);
}

static void
bare_ndk_text_view_set_hint(js_env_t *env, bare_ndk_text_view_t view, std::optional<std::string> hint) {
  view.get_class().get_method<void(java_object_t<"java/lang/CharSequence">)>("setHint")(view, bare_ndk__char_sequence(hint));
}

// A line spacing with a multiplier of one and nothing added is the spacing of
// the font, which is how it is reset. Android has no way to go back to the line
// height of the font, so resetting it sets a line exactly as tall as the paint
// draws one.
static void
bare_ndk_text_view_exports(js_env_t *env, js_value_t *exports) {
  using typeface_t = java_object_t<"android/graphics/Typeface">;

  BARE_NDK_EXPORT("textViewInit", bare_ndk__new_with_context<"android/widget/TextView">)
  BARE_NDK_EXPORT("textViewGetText", bare_ndk_text_view_get_text)
  BARE_NDK_EXPORT("textViewSetText", bare_ndk_text_view_set_text)
  BARE_NDK_EXPORT("textViewGetEllipsize", bare_ndk_text_view_get_ellipsize)
  BARE_NDK_EXPORT("textViewSetEllipsize", bare_ndk_text_view_set_ellipsize)
  BARE_NDK_EXPORT("textViewGetHint", bare_ndk_text_view_get_hint)
  BARE_NDK_EXPORT("textViewSetHint", bare_ndk_text_view_set_hint)
  BARE_NDK_EXPORT("textViewSetLineSpacing", bare_ndk__method<"android/widget/TextView", "setLineSpacing", void(float, float)>)
  BARE_NDK_EXPORT("textViewGetLineSpacingExtra", bare_ndk__method<"android/widget/TextView", "getLineSpacingExtra", float()>)
  BARE_NDK_EXPORT("textViewGetLineSpacingMultiplier", bare_ndk__method<"android/widget/TextView", "getLineSpacingMultiplier", float()>)
  BARE_NDK_EXPORT("textViewGetTextSize", bare_ndk__method<"android/widget/TextView", "getTextSize", float()>)
  BARE_NDK_EXPORT("textViewGetLineCount", bare_ndk__method<"android/widget/TextView", "getLineCount", int32_t()>)
  BARE_NDK_EXPORT("textViewGetSelectionStart", bare_ndk__method<"android/widget/TextView", "getSelectionStart", int32_t()>)
  BARE_NDK_EXPORT("textViewGetSelectionEnd", bare_ndk__method<"android/widget/TextView", "getSelectionEnd", int32_t()>)
  BARE_NDK_EXPORT("textViewSetTextSize", bare_ndk__method<"android/widget/TextView", "setTextSize", void(int32_t, float)>)
  BARE_NDK_EXPORT("textViewGetLineHeight", bare_ndk__method<"android/widget/TextView", "getLineHeight", int32_t()>)
  BARE_NDK_EXPORT("textViewSetLineHeight", bare_ndk__method<"android/widget/TextView", "setLineHeight", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetCurrentTextColor", bare_ndk__method<"android/widget/TextView", "getCurrentTextColor", int32_t()>)
  BARE_NDK_EXPORT("textViewSetTextColor", bare_ndk__method<"android/widget/TextView", "setTextColor", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetTypeface", bare_ndk__method<"android/widget/TextView", "getTypeface", typeface_t()>)
  BARE_NDK_EXPORT("textViewSetTypeface", bare_ndk__method<"android/widget/TextView", "setTypeface", void(typeface_t)>)
  BARE_NDK_EXPORT("textViewGetGravity", bare_ndk__method<"android/widget/TextView", "getGravity", int32_t()>)
  BARE_NDK_EXPORT("textViewSetGravity", bare_ndk__method<"android/widget/TextView", "setGravity", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetJustificationMode", bare_ndk__method<"android/widget/TextView", "getJustificationMode", int32_t()>)
  BARE_NDK_EXPORT("textViewSetJustificationMode", bare_ndk__method<"android/widget/TextView", "setJustificationMode", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetMaxLines", bare_ndk__method<"android/widget/TextView", "getMaxLines", int32_t()>)
  BARE_NDK_EXPORT("textViewSetMaxLines", bare_ndk__method<"android/widget/TextView", "setMaxLines", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetCurrentHintTextColor", bare_ndk__method<"android/widget/TextView", "getCurrentHintTextColor", int32_t()>)
  BARE_NDK_EXPORT("textViewSetHintTextColor", bare_ndk__method<"android/widget/TextView", "setHintTextColor", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetInputType", bare_ndk__method<"android/widget/TextView", "getInputType", int32_t()>)
  BARE_NDK_EXPORT("textViewSetInputType", bare_ndk__method<"android/widget/TextView", "setInputType", void(int32_t)>)
  BARE_NDK_EXPORT("textViewGetImeOptions", bare_ndk__method<"android/widget/TextView", "getImeOptions", int32_t()>)
  BARE_NDK_EXPORT("textViewSetImeOptions", bare_ndk__method<"android/widget/TextView", "setImeOptions", void(int32_t)>)
}
