#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_progress_bar_exports(js_env_t *env, js_object_t exports) {
  using drawable_t = java_object_t<"android/graphics/drawable/Drawable">;
  using color_state_list_t = java_object_t<"android/content/res/ColorStateList">;

  BARE_NDK_EXPORT("progressBarInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/ProgressBar">)
  BARE_NDK_EXPORT("progressBarIsIndeterminate", bare_ndk__method<"android/widget/ProgressBar", "isIndeterminate", bool()>)
  BARE_NDK_EXPORT("progressBarSetIndeterminate", bare_ndk__method<"android/widget/ProgressBar", "setIndeterminate", void(bool)>)
  BARE_NDK_EXPORT("progressBarGetIndeterminateDrawable", bare_ndk__method<"android/widget/ProgressBar", "getIndeterminateDrawable", drawable_t()>)
  BARE_NDK_EXPORT("progressBarSetIndeterminateDrawable", bare_ndk__method<"android/widget/ProgressBar", "setIndeterminateDrawable", void(drawable_t)>)
  BARE_NDK_EXPORT("progressBarGetIndeterminateTintList", bare_ndk__method<"android/widget/ProgressBar", "getIndeterminateTintList", color_state_list_t()>)
  BARE_NDK_EXPORT("progressBarSetIndeterminateTintList", bare_ndk__method<"android/widget/ProgressBar", "setIndeterminateTintList", void(color_state_list_t)>)
}
