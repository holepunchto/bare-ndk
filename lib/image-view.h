#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "bridging.h"

static std::string
bare_ndk_image_view_get_scale_type(js_env_t *env, java_object_t<"android/widget/ImageView"> view) {
  return bare_ndk__enum_name(view.get_class().get_method<java_object_t<"android/widget/ImageView$ScaleType">()>("getScaleType")(view));
}

static void
bare_ndk_image_view_set_scale_type(js_env_t *env, java_object_t<"android/widget/ImageView"> view, std::string scale_type) {
  view.get_class().get_method<void(java_object_t<"android/widget/ImageView$ScaleType">)>("setScaleType")(view, bare_ndk__enum<"android/widget/ImageView$ScaleType">(scale_type));
}

static void
bare_ndk_image_view_exports(js_env_t *env, js_object_t exports) {
  using color_state_list_t = java_object_t<"android/content/res/ColorStateList">;

  BARE_NDK_EXPORT("imageViewInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/ImageView">)
  BARE_NDK_EXPORT("imageViewSetImageBitmap", bare_ndk__method<"android/widget/ImageView", "setImageBitmap", void(java_object_t<"android/graphics/Bitmap">)>)
  BARE_NDK_EXPORT("imageViewGetScaleType", bare_ndk_image_view_get_scale_type)
  BARE_NDK_EXPORT("imageViewSetScaleType", bare_ndk_image_view_set_scale_type)
  BARE_NDK_EXPORT("imageViewGetImageTintList", bare_ndk__method<"android/widget/ImageView", "getImageTintList", color_state_list_t()>)
  BARE_NDK_EXPORT("imageViewSetImageTintList", bare_ndk__method<"android/widget/ImageView", "setImageTintList", void(color_state_list_t)>)
}
