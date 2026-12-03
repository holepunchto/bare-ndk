#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_scroll_view_event_scroll_changed = 1 << 0,
};

static void
bare_ndk_scroll_view__on_scroll(java_env_t env, java_object_t<"to/holepunch/bare/ndk/ScrollView"> receiver, int32_t x, int32_t y, int32_t old_x, int32_t old_y) {
  bare_ndk__emit(receiver, "scrollChanged", 4, (const double[]) {double(x), double(y), double(old_x), double(old_y)});
}

static void
bare_ndk_horizontal_scroll_view__on_scroll(java_env_t env, java_object_t<"to/holepunch/bare/ndk/HorizontalScrollView"> receiver, int32_t x, int32_t y, int32_t old_x, int32_t old_y) {
  bare_ndk__emit(receiver, "scrollChanged", 4, (const double[]) {double(x), double(y), double(old_x), double(old_y)});
}

static void
bare_ndk_scroll_view_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/ScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/ScrollView">(jni))
    .register_natives(java_native_method_t<bare_ndk_scroll_view__on_scroll>("onScroll"));

  java_class_t<"to/holepunch/bare/ndk/HorizontalScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/HorizontalScrollView">(jni))
    .register_natives(java_native_method_t<bare_ndk_horizontal_scroll_view__on_scroll>("onScroll"));
}

static js_value_t *
bare_ndk_scroll_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"to/holepunch/bare/ndk/ScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/ScrollView">(jni));

  return bare_ndk__tag(env, state, init(context));
}

static js_value_t *
bare_ndk_scroll_view_event_mask(js_env_t *env, js_callback_info_t *info) {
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

  int32_t mask;
  err = js_get_value(env, js_number_t(argv[1]), mask);
  assert(err == 0);

  view.get_class().get_method<void(int32_t)>("setEvents")(view, mask);

  return nullptr;
}

// `ScrollView` only scrolls vertically and `HorizontalScrollView` only
// horizontally, so the axis is chosen when the view is made.
static js_value_t *
bare_ndk_horizontal_scroll_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"to/holepunch/bare/ndk/HorizontalScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/HorizontalScrollView">(jni));

  return bare_ndk__tag(env, state, init(context));
}
