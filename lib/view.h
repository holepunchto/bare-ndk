#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static js_value_t *
bare_ndk_view_background_color(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  int32_t color;
  err = js_get_value(env, js_number_t(argv[1]), color);
  assert(err == 0);

  auto set_background_color = view.get_class().get_method<void(int32_t)>("setBackgroundColor");

  set_background_color(view, color);

  return nullptr;
}

static js_value_t *
bare_ndk_view_scroll_x(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_int32(env, view.get_class().get_method<int32_t()>("getScrollX")(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_scroll_y(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_int32(env, view.get_class().get_method<int32_t()>("getScrollY")(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_scroll_to(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 3);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  int32_t x, y;

  err = js_get_value(env, js_number_t(argv[1]), x);
  assert(err == 0);

  err = js_get_value(env, js_number_t(argv[2]), y);
  assert(err == 0);

  view.get_class().get_method<void(int32_t, int32_t)>("scrollTo")(view, x, y);

  return nullptr;
}

static js_value_t *
bare_ndk_view_width(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto get_width = view.get_class().get_method<int32_t()>("getWidth");

  js_value_t *result;
  err = js_create_int32(env, get_width(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto get_height = view.get_class().get_method<int32_t()>("getHeight");

  js_value_t *result;
  err = js_create_int32(env, get_height(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_default_focus_highlight_enabled(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_get_boolean(env, view.get_class().get_method<bool()>("getDefaultFocusHighlightEnabled")(view), &result);
    assert(err == 0);

    return result;
  }

  bool enabled;
  err = js_get_value(env, js_boolean_t(argv[1]), enabled);
  assert(err == 0);

  view.get_class().get_method<void(bool)>("setDefaultFocusHighlightEnabled")(view, enabled);

  return nullptr;
}

static js_value_t *
bare_ndk_view_alpha(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_double(env, view.get_class().get_method<float()>("getAlpha")(view), &result);
    assert(err == 0);

    return result;
  }

  double alpha;
  err = js_get_value(env, js_number_t(argv[1]), alpha);
  assert(err == 0);

  view.get_class().get_method<void(float)>("setAlpha")(view, static_cast<float>(alpha));

  return nullptr;
}

static js_value_t *
bare_ndk_view_clip_to_outline(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_get_boolean(env, view.get_class().get_method<bool()>("getClipToOutline")(view), &result);
    assert(err == 0);

    return result;
  }

  bool clip;
  err = js_get_value(env, js_boolean_t(argv[1]), clip);
  assert(err == 0);

  view.get_class().get_method<void(bool)>("setClipToOutline")(view, clip);

  return nullptr;
}

static js_value_t *
bare_ndk_view_background(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    auto drawable = view.get_class().get_method<java_object_t<"android/graphics/drawable/Drawable">()>("getBackground")(view);

    if (static_cast<jobject>(drawable) == nullptr) {
      js_value_t *result;
      err = js_get_null(env, &result);
      assert(err == 0);

      return result;
    }

    return bare_ndk__tag(env, state, drawable);
  }

  java_object_t<"android/graphics/drawable/Drawable"> drawable;
  err = bare_ndk__read_optional_object(env, state, argv[1], "drawable", &drawable);
  if (err < 0) return nullptr;

  view.get_class().get_method<void(java_object_t<"android/graphics/drawable/Drawable">)>("setBackground")(view, drawable);

  return nullptr;
}

static js_value_t *
bare_ndk_view_window_insets_controller(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto controller = view.get_class()
                      .get_method<java_object_t<"android/view/WindowInsetsController">()>("getWindowInsetsController")(view);

  if (controller == nullptr) {
    js_value_t *result;
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_ndk__tag(env, state, controller);
}

static js_value_t *
bare_ndk_view_dispatch_touch_event(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  java_object_t<"android/view/MotionEvent"> event;
  err = bare_ndk__read_object(env, state, argv[1], "event", &event);
  if (err < 0) return nullptr;

  auto handled = view.get_class().get_method<bool(java_object_t<"android/view/MotionEvent">)>("dispatchTouchEvent")(view, event);

  js_value_t *result;
  err = js_get_boolean(env, handled, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_location_in_window(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  JNIEnv *jni = bare_jni_env();

  auto location = java_array_t<int>(jni, 2);

  view.get_class().get_method<void(java_array_t<int>)>("getLocationInWindow")(view, location);

  js_value_t *elements[2];

  for (uint32_t i = 0; i < 2; i++) {
    err = js_create_int32(env, location[i], &elements[i]);
    assert(err == 0);
  }

  js_value_t *result;
  err = js_create_array_with_elements(env, elements, 2, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_root_view(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto root = view.get_class().get_method<java_object_t<"android/view/View">()>("getRootView")(view);

  return bare_ndk__tag(env, state, root);
}

static js_value_t *
bare_ndk_view_root_window_insets(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto get_insets = view.get_class().get_method<java_object_t<"android/view/WindowInsets">()>("getRootWindowInsets");

  auto insets = get_insets(view);

  if (static_cast<jobject>(insets) == nullptr) {
    js_value_t *result;
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  return bare_ndk__tag(env, state, insets);
}

static js_value_t *
bare_ndk_view_enabled(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  auto type = view.get_class();

  if (argc == 1) {
    js_value_t *result;
    err = js_get_boolean(env, type.get_method<bool()>("isEnabled")(view), &result);
    assert(err == 0);

    return result;
  }

  bool enabled;
  err = js_get_value(env, js_boolean_t(argv[1]), enabled);
  assert(err == 0);

  type.get_method<void(bool)>("setEnabled")(view, enabled);

  return nullptr;
}

static js_value_t *
bare_ndk_view_set_padding(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 5;
  js_value_t *argv[5];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 5);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  int32_t left;
  err = js_get_value(env, js_number_t(argv[1]), left);
  assert(err == 0);

  int32_t top;
  err = js_get_value(env, js_number_t(argv[2]), top);
  assert(err == 0);

  int32_t right;
  err = js_get_value(env, js_number_t(argv[3]), right);
  assert(err == 0);

  int32_t bottom;
  err = js_get_value(env, js_number_t(argv[4]), bottom);
  assert(err == 0);

  view.get_class().get_method<void(int32_t, int32_t, int32_t, int32_t)>("setPadding")(view, left, top, right, bottom);

  return nullptr;
}

// Set as separate properties instead of a matrix, because a matrix set through
// `setAnimationMatrix` is drawn but not hit tested. The view would be touched
// where it is not drawn.
#define V(name, setter, getter) \
  static js_value_t * \
  bare_ndk_view_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    java_object_t<"android/view/View"> view; \
    err = bare_ndk__read_object(env, state, argv[0], "view", &view); \
    if (err < 0) return nullptr; \
\
    if (argc == 1) { \
      js_value_t *result; \
      err = js_create_double(env, view.get_class().get_method<float()>(getter)(view), &result); \
      assert(err == 0); \
\
      return result; \
    } \
\
    double value; \
    err = js_get_value(env, js_number_t(argv[1]), value); \
    assert(err == 0); \
\
    view.get_class().get_method<void(float)>(setter)(view, static_cast<float>(value)); \
\
    return nullptr; \
  }

V(translation_x, "setTranslationX", "getTranslationX")
V(translation_y, "setTranslationY", "getTranslationY")
V(translation_z, "setTranslationZ", "getTranslationZ")
V(scale_x, "setScaleX", "getScaleX")
V(scale_y, "setScaleY", "getScaleY")
V(rotation, "setRotation", "getRotation")
V(rotation_x, "setRotationX", "getRotationX")
V(rotation_y, "setRotationY", "getRotationY")
V(pivot_x, "setPivotX", "getPivotX")
V(pivot_y, "setPivotY", "getPivotY")
V(camera_distance, "setCameraDistance", "getCameraDistance")
V(elevation, "setElevation", "getElevation")
#undef V

#define V(name, setter, getter) \
  static js_value_t * \
  bare_ndk_view_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    java_object_t<"android/view/View"> view; \
    err = bare_ndk__read_object(env, state, argv[0], "view", &view); \
    if (err < 0) return nullptr; \
\
    if (argc == 1) { \
      js_value_t *result; \
      err = js_create_int32(env, view.get_class().get_method<int32_t()>(getter)(view), &result); \
      assert(err == 0); \
\
      return result; \
    } \
\
    int32_t value; \
    err = js_get_value(env, js_number_t(argv[1]), value); \
    assert(err == 0); \
\
    view.get_class().get_method<void(int32_t)>(setter)(view, value); \
\
    return nullptr; \
  }

V(outline_ambient_shadow_color, "setOutlineAmbientShadowColor", "getOutlineAmbientShadowColor")
V(outline_spot_shadow_color, "setOutlineSpotShadowColor", "getOutlineSpotShadowColor")
V(visibility, "setVisibility", "getVisibility")
#undef V

static js_value_t *
bare_ndk_view_measure(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  int32_t width;
  err = js_get_value(env, js_number_t(argv[1]), width);
  assert(err == 0);

  int32_t height;
  err = js_get_value(env, js_number_t(argv[2]), height);
  assert(err == 0);

  view.get_class().get_method<void(int32_t, int32_t)>("measure")(view, width, height);

  return nullptr;
}

#define V(name, getter) \
  static js_value_t * \
  bare_ndk_view_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 1; \
    js_value_t *argv[1]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1); \
\
    java_object_t<"android/view/View"> view; \
    err = bare_ndk__read_object(env, state, argv[0], "view", &view); \
    if (err < 0) return nullptr; \
\
    js_value_t *result; \
    err = js_create_int32(env, view.get_class().get_method<int32_t()>(getter)(view), &result); \
    assert(err == 0); \
\
    return result; \
  }

V(measured_width, "getMeasuredWidth")
V(measured_height, "getMeasuredHeight")
#undef V

#define V(name, method) \
  static js_value_t * \
  bare_ndk_view_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 1; \
    js_value_t *argv[1]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1); \
\
    java_object_t<"android/view/View"> view; \
    err = bare_ndk__read_object(env, state, argv[0], "view", &view); \
    if (err < 0) return nullptr; \
\
    view.get_class().get_method<void()>(method)(view); \
\
    return nullptr; \
  }

V(refresh_drawable_state, "refreshDrawableState")
V(jump_drawables_to_current_state, "jumpDrawablesToCurrentState")
#undef V

static js_value_t *
bare_ndk_view_make_measure_spec(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  int32_t size;
  err = js_get_value(env, js_number_t(argv[0]), size);
  assert(err == 0);

  int32_t mode;
  err = js_get_value(env, js_number_t(argv[1]), mode);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/view/View$MeasureSpec">(jni, bare_ndk__class<"android/view/View$MeasureSpec">(jni));

  js_value_t *result;
  err = js_create_int32(env, type.get_static_method<int32_t(int32_t, int32_t)>("makeMeasureSpec")(size, mode), &result);
  assert(err == 0);

  return result;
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

static js_value_t *
bare_ndk_view_request_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_get_boolean(env, view.get_class().get_method<bool()>("requestFocus")(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_view_clear_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[0], "view", &view);
  if (err < 0) return nullptr;

  view.get_class().get_method<void()>("clearFocus")(view);

  return nullptr;
}
