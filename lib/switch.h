#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_switch_event_checked_changed = 1 << 0,
  bare_ndk_switch_event_focus_changed = 1 << 1,
};

static void
bare_ndk_switch__on_checked(java_env_t env, java_object_t<"to/holepunch/bare/ndk/Switch"> receiver, bool checked) {
  bare_ndk__emit(receiver, "checkedChanged", 1, (const double[]) {checked ? 1.0 : 0.0});
}

static void
bare_ndk_switch__on_focus(java_env_t env, java_object_t<"to/holepunch/bare/ndk/Switch"> receiver, bool focused, int32_t direction, java_object_t<"android/graphics/Rect"> previous) {
  bare_ndk__emit_with(receiver, "focusChanged", [&](js_env_t *env, js_value_t **argv) {
    int err;

    err = js_create_int32(env, focused ? 1 : 0, &argv[0]);
    assert(err == 0);

    err = js_create_int32(env, direction, &argv[1]);
    assert(err == 0);

    argv[2] = bare_ndk__rect(env, previous);

    return 3;
  });
}

static void
bare_ndk_switch_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/Switch">(jni, bare_ndk__class<"to/holepunch/bare/ndk/Switch">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_switch__on_checked>("onChecked"),
      java_native_method_t<bare_ndk_switch__on_focus>("onFocus")
    );
}

static js_value_t *
bare_ndk_switch_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"to/holepunch/bare/ndk/Switch">(jni, bare_ndk__class<"to/holepunch/bare/ndk/Switch">(jni));

  return bare_ndk__tag(env, state, init(context));
}

static js_value_t *
bare_ndk_switch_event_mask(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"to/holepunch/bare/ndk/Switch"> view;
  err = bare_ndk__read_object(env, state, argv[0], "switch", &view);
  if (err < 0) return nullptr;

  int32_t mask;
  err = js_get_value(env, js_number_t(argv[1]), mask);
  assert(err == 0);

  view.get_class().get_method<void(int32_t)>("setEvents")(view, mask);

  return nullptr;
}

static js_value_t *
bare_ndk_switch_checked(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"to/holepunch/bare/ndk/Switch"> view;
  err = bare_ndk__read_object(env, state, argv[0], "switch", &view);
  if (err < 0) return nullptr;

  auto type = view.get_class();

  js_value_t *result = nullptr;

  if (argc == 1) {
    err = js_get_boolean(env, type.get_method<bool()>("isChecked")(view), &result);
    assert(err == 0);
  } else {
    bool checked;
    err = js_get_value(env, js_boolean_t(argv[1]), checked);
    assert(err == 0);

    type.get_method<void(bool)>("setChecked")(view, checked);
  }

  return result;
}

#define BARE_NDK_SWITCH_OBJECT(name, type, getter, setter) \
  static js_value_t * \
  bare_ndk_switch_##name(js_env_t *env, js_callback_info_t *info) { \
    return bare_ndk__object_property<"android/widget/Switch", type>(env, info, getter, setter); \
  }

BARE_NDK_SWITCH_OBJECT(thumb_drawable, "android/graphics/drawable/Drawable", "getThumbDrawable", "setThumbDrawable")
BARE_NDK_SWITCH_OBJECT(track_drawable, "android/graphics/drawable/Drawable", "getTrackDrawable", "setTrackDrawable")
BARE_NDK_SWITCH_OBJECT(thumb_tint_list, "android/content/res/ColorStateList", "getThumbTintList", "setThumbTintList")
BARE_NDK_SWITCH_OBJECT(track_tint_list, "android/content/res/ColorStateList", "getTrackTintList", "setTrackTintList")
#undef BARE_NDK_SWITCH_OBJECT
