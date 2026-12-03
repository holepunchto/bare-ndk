#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "bridging.h"

// An item can hold a URI or an intent instead of text. Coercing is how Android
// turns either into text.
static std::optional<std::string>
bare_ndk_clip_data_item_coerce_to_text(js_env_t *env, java_object_t<"android/content/ClipData$Item"> item) {
  auto text = item.get_class().get_method<java_object_t<"java/lang/CharSequence">(java_object_t<"android/content/Context">)>("coerceToText")(item, bare_ndk__context());

  if (static_cast<jobject>(text) == nullptr) return std::nullopt;

  return text.get_class().get_method<std::string()>("toString")(text);
}

static void
bare_ndk_clip_data_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("clipDataNewPlainText", bare_ndk__static_method<"android/content/ClipData", "newPlainText", java_object_t<"android/content/ClipData">(java_object_t<"java/lang/CharSequence">, java_object_t<"java/lang/CharSequence">)>)
  BARE_NDK_EXPORT("clipDataGetItemCount", bare_ndk__method<"android/content/ClipData", "getItemCount", int32_t()>)
  BARE_NDK_EXPORT("clipDataGetItemAt", bare_ndk__method<"android/content/ClipData", "getItemAt", java_object_t<"android/content/ClipData$Item">(int32_t)>)
  BARE_NDK_EXPORT("clipDataItemCoerceToText", bare_ndk_clip_data_item_coerce_to_text)
}
