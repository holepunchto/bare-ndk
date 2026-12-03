#pragma once

#include <vector>

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

static void
bare_ndk_gradient_drawable_set_corner_radii(js_env_t *env, java_object_t<"android/graphics/drawable/GradientDrawable"> drawable, std::vector<float> values) {
  JNIEnv *jni = bare_jni_env();

  java_array_t<float> radii(jni, values.size());

  // Copied, because JNI may hand back a copy of pinned elements, and anything
  // written through it would only reach Java after the call that needs it.
  radii.copy_from(values);

  drawable.get_class().get_method<void(java_array_t<float>)>("setCornerRadii")(drawable, radii);
}

static void
bare_ndk_drawable_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("gradientDrawableInit", bare_ndk__constructor<"android/graphics/drawable/GradientDrawable", void()>)
  BARE_NDK_EXPORT("gradientDrawableSetColor", bare_ndk__method<"android/graphics/drawable/GradientDrawable", "setColor", void(int32_t)>)
  BARE_NDK_EXPORT("gradientDrawableSetCornerRadius", bare_ndk__method<"android/graphics/drawable/GradientDrawable", "setCornerRadius", void(float)>)
  BARE_NDK_EXPORT("gradientDrawableSetCornerRadii", bare_ndk_gradient_drawable_set_corner_radii)
  BARE_NDK_EXPORT("gradientDrawableSetStroke", bare_ndk__method<"android/graphics/drawable/GradientDrawable", "setStroke", void(int32_t, int32_t)>)
  BARE_NDK_EXPORT("gradientDrawableSetDashedStroke", bare_ndk__method<"android/graphics/drawable/GradientDrawable", "setStroke", void(int32_t, int32_t, float, float)>)
  BARE_NDK_EXPORT("drawableGetBounds", bare_ndk__method<"android/graphics/drawable/Drawable", "getBounds", java_object_t<"android/graphics/Rect">()>)
  BARE_NDK_EXPORT("drawableSetBounds", bare_ndk__method<"android/graphics/drawable/Drawable", "setBounds", void(int32_t, int32_t, int32_t, int32_t)>)
}
