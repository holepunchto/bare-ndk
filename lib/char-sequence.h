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
bare_ndk_char_sequence_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("charSequenceLength", bare_ndk__method<"java/lang/CharSequence", "length", int32_t()>)
  BARE_NDK_EXPORT("charSequenceToString", bare_ndk__method<"java/lang/CharSequence", "toString", std::string()>)
}
