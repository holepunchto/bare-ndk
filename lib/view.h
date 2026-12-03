#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <vector>

#include "bridging.h"

static std::vector<int32_t>
bare_ndk_view_get_location_in_window(js_env_t *env, java_object_t<"android/view/View"> view) {
  auto location = java_array_t<int>(bare_jni_env(), 2);

  view.get_class().get_method<void(java_array_t<int>)>("getLocationInWindow")(view, location);

  return {location[0], location[1]};
}

static int32_t
bare_ndk__measure_spec_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/view/View$MeasureSpec">(jni, bare_ndk__class<"android/view/View$MeasureSpec">(jni));

  return type.get_static_field<int32_t>(name).get();
}

static int32_t
bare_ndk__view_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/view/View">(jni, bare_ndk__class<"android/view/View">(jni));

  return type.get_static_field<int32_t>(name).get();
}

// The transform is set as separate properties instead of a matrix, because a
// matrix set through `setAnimationMatrix` is drawn but not hit tested. The view
// would be touched where it is not drawn.
static void
bare_ndk_view_exports(js_env_t *env, js_object_t exports) {
  using drawable_t = java_object_t<"android/graphics/drawable/Drawable">;

  BARE_NDK_EXPORT("viewSetBackgroundColor", bare_ndk__method<"android/view/View", "setBackgroundColor", void(int32_t)>)
  BARE_NDK_EXPORT("viewGetWidth", bare_ndk__method<"android/view/View", "getWidth", int32_t()>)
  BARE_NDK_EXPORT("viewGetHeight", bare_ndk__method<"android/view/View", "getHeight", int32_t()>)
  BARE_NDK_EXPORT("viewGetScrollX", bare_ndk__method<"android/view/View", "getScrollX", int32_t()>)
  BARE_NDK_EXPORT("viewGetScrollY", bare_ndk__method<"android/view/View", "getScrollY", int32_t()>)
  BARE_NDK_EXPORT("viewGetMeasuredWidth", bare_ndk__method<"android/view/View", "getMeasuredWidth", int32_t()>)
  BARE_NDK_EXPORT("viewGetMeasuredHeight", bare_ndk__method<"android/view/View", "getMeasuredHeight", int32_t()>)
  BARE_NDK_EXPORT("viewRequestFocus", bare_ndk__method<"android/view/View", "requestFocus", bool()>)
  BARE_NDK_EXPORT("viewScrollTo", bare_ndk__method<"android/view/View", "scrollTo", void(int32_t, int32_t)>)
  BARE_NDK_EXPORT("viewSetPadding", bare_ndk__method<"android/view/View", "setPadding", void(int32_t, int32_t, int32_t, int32_t)>)
  BARE_NDK_EXPORT("viewMeasure", bare_ndk__method<"android/view/View", "measure", void(int32_t, int32_t)>)
  BARE_NDK_EXPORT("viewClearFocus", bare_ndk__method<"android/view/View", "clearFocus", void()>)
  BARE_NDK_EXPORT("viewRefreshDrawableState", bare_ndk__method<"android/view/View", "refreshDrawableState", void()>)
  BARE_NDK_EXPORT("viewJumpDrawablesToCurrentState", bare_ndk__method<"android/view/View", "jumpDrawablesToCurrentState", void()>)
  BARE_NDK_EXPORT("viewGetRootView", bare_ndk__method<"android/view/View", "getRootView", java_object_t<"android/view/View">()>)
  BARE_NDK_EXPORT("viewGetRootWindowInsets", bare_ndk__method<"android/view/View", "getRootWindowInsets", java_object_t<"android/view/WindowInsets">()>)
  BARE_NDK_EXPORT("viewGetWindowInsetsController", bare_ndk__method<"android/view/View", "getWindowInsetsController", java_object_t<"android/view/WindowInsetsController">()>)
  BARE_NDK_EXPORT("viewDispatchTouchEvent", bare_ndk__method<"android/view/View", "dispatchTouchEvent", bool(java_object_t<"android/view/MotionEvent">)>)
  BARE_NDK_EXPORT("viewGetLocationInWindow", bare_ndk_view_get_location_in_window)
  BARE_NDK_EXPORT("viewMakeMeasureSpec", bare_ndk__static_method<"android/view/View$MeasureSpec", "makeMeasureSpec", int32_t(int32_t, int32_t)>)
  BARE_NDK_EXPORT("viewGetDefaultFocusHighlightEnabled", bare_ndk__method<"android/view/View", "getDefaultFocusHighlightEnabled", bool()>)
  BARE_NDK_EXPORT("viewSetDefaultFocusHighlightEnabled", bare_ndk__method<"android/view/View", "setDefaultFocusHighlightEnabled", void(bool)>)
  BARE_NDK_EXPORT("viewGetVisibility", bare_ndk__method<"android/view/View", "getVisibility", int32_t()>)
  BARE_NDK_EXPORT("viewSetVisibility", bare_ndk__method<"android/view/View", "setVisibility", void(int32_t)>)
  BARE_NDK_EXPORT("viewGetAlpha", bare_ndk__method<"android/view/View", "getAlpha", float()>)
  BARE_NDK_EXPORT("viewSetAlpha", bare_ndk__method<"android/view/View", "setAlpha", void(float)>)
  BARE_NDK_EXPORT("viewGetTranslationX", bare_ndk__method<"android/view/View", "getTranslationX", float()>)
  BARE_NDK_EXPORT("viewSetTranslationX", bare_ndk__method<"android/view/View", "setTranslationX", void(float)>)
  BARE_NDK_EXPORT("viewGetTranslationY", bare_ndk__method<"android/view/View", "getTranslationY", float()>)
  BARE_NDK_EXPORT("viewSetTranslationY", bare_ndk__method<"android/view/View", "setTranslationY", void(float)>)
  BARE_NDK_EXPORT("viewGetTranslationZ", bare_ndk__method<"android/view/View", "getTranslationZ", float()>)
  BARE_NDK_EXPORT("viewSetTranslationZ", bare_ndk__method<"android/view/View", "setTranslationZ", void(float)>)
  BARE_NDK_EXPORT("viewGetScaleX", bare_ndk__method<"android/view/View", "getScaleX", float()>)
  BARE_NDK_EXPORT("viewSetScaleX", bare_ndk__method<"android/view/View", "setScaleX", void(float)>)
  BARE_NDK_EXPORT("viewGetScaleY", bare_ndk__method<"android/view/View", "getScaleY", float()>)
  BARE_NDK_EXPORT("viewSetScaleY", bare_ndk__method<"android/view/View", "setScaleY", void(float)>)
  BARE_NDK_EXPORT("viewGetRotation", bare_ndk__method<"android/view/View", "getRotation", float()>)
  BARE_NDK_EXPORT("viewSetRotation", bare_ndk__method<"android/view/View", "setRotation", void(float)>)
  BARE_NDK_EXPORT("viewGetRotationX", bare_ndk__method<"android/view/View", "getRotationX", float()>)
  BARE_NDK_EXPORT("viewSetRotationX", bare_ndk__method<"android/view/View", "setRotationX", void(float)>)
  BARE_NDK_EXPORT("viewGetRotationY", bare_ndk__method<"android/view/View", "getRotationY", float()>)
  BARE_NDK_EXPORT("viewSetRotationY", bare_ndk__method<"android/view/View", "setRotationY", void(float)>)
  BARE_NDK_EXPORT("viewGetPivotX", bare_ndk__method<"android/view/View", "getPivotX", float()>)
  BARE_NDK_EXPORT("viewSetPivotX", bare_ndk__method<"android/view/View", "setPivotX", void(float)>)
  BARE_NDK_EXPORT("viewGetPivotY", bare_ndk__method<"android/view/View", "getPivotY", float()>)
  BARE_NDK_EXPORT("viewSetPivotY", bare_ndk__method<"android/view/View", "setPivotY", void(float)>)
  BARE_NDK_EXPORT("viewGetCameraDistance", bare_ndk__method<"android/view/View", "getCameraDistance", float()>)
  BARE_NDK_EXPORT("viewSetCameraDistance", bare_ndk__method<"android/view/View", "setCameraDistance", void(float)>)
  BARE_NDK_EXPORT("viewGetElevation", bare_ndk__method<"android/view/View", "getElevation", float()>)
  BARE_NDK_EXPORT("viewSetElevation", bare_ndk__method<"android/view/View", "setElevation", void(float)>)
  BARE_NDK_EXPORT("viewGetOutlineAmbientShadowColor", bare_ndk__method<"android/view/View", "getOutlineAmbientShadowColor", int32_t()>)
  BARE_NDK_EXPORT("viewSetOutlineAmbientShadowColor", bare_ndk__method<"android/view/View", "setOutlineAmbientShadowColor", void(int32_t)>)
  BARE_NDK_EXPORT("viewGetOutlineSpotShadowColor", bare_ndk__method<"android/view/View", "getOutlineSpotShadowColor", int32_t()>)
  BARE_NDK_EXPORT("viewSetOutlineSpotShadowColor", bare_ndk__method<"android/view/View", "setOutlineSpotShadowColor", void(int32_t)>)
  BARE_NDK_EXPORT("viewIsEnabled", bare_ndk__method<"android/view/View", "isEnabled", bool()>)
  BARE_NDK_EXPORT("viewSetEnabled", bare_ndk__method<"android/view/View", "setEnabled", void(bool)>)
  BARE_NDK_EXPORT("viewGetClipToOutline", bare_ndk__method<"android/view/View", "getClipToOutline", bool()>)
  BARE_NDK_EXPORT("viewSetClipToOutline", bare_ndk__method<"android/view/View", "setClipToOutline", void(bool)>)
  BARE_NDK_EXPORT("viewGetBackground", bare_ndk__method<"android/view/View", "getBackground", drawable_t()>)
  BARE_NDK_EXPORT("viewSetBackground", bare_ndk__method<"android/view/View", "setBackground", void(drawable_t)>)

  BARE_NDK_CONSTANT("VIEW_VISIBLE", bare_ndk__view_constant("VISIBLE"))
  BARE_NDK_CONSTANT("VIEW_INVISIBLE", bare_ndk__view_constant("INVISIBLE"))
  BARE_NDK_CONSTANT("VIEW_GONE", bare_ndk__view_constant("GONE"))
  BARE_NDK_CONSTANT("MEASURE_SPEC_UNSPECIFIED", bare_ndk__measure_spec_constant("UNSPECIFIED"))
  BARE_NDK_CONSTANT("MEASURE_SPEC_EXACTLY", bare_ndk__measure_spec_constant("EXACTLY"))
  BARE_NDK_CONSTANT("MEASURE_SPEC_AT_MOST", bare_ndk__measure_spec_constant("AT_MOST"))
}
