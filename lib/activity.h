#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <android/native_activity.h>

#include "bridging.h"

extern ANativeActivity *bare_native_activity;

// Matches `Activity`, which is where the mask is checked.
enum {
  bare_ndk_activity_event_configuration_changed = 1 << 0,
};

static void
bare_ndk_activity__on_configuration(java_env_t env, java_object_t<"to/holepunch/bare/Activity"> receiver, java_object_t<"android/content/res/Configuration"> configuration) {
  bare_ndk__emit_with(receiver, "configurationChanged", [&](js_env_t *env, js_value_t **argv) {
    argv[0] = bare_ndk__configuration(env, configuration);

    return 1;
  });
}

static void
bare_ndk_activity_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/Activity">(jni, bare_ndk__class<"to/holepunch/bare/Activity">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_activity__on_configuration>("onConfiguration")
    );
}

static js_value_t *
bare_ndk_activity_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  auto activity = java_object_t<"android/app/Activity">(bare_jni_env(), bare_native_activity->clazz);

  return bare_ndk__tag(env, state, activity);
}

static js_value_t *
bare_ndk_activity_set_content_view(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/app/Activity"> activity;
  err = bare_ndk__read_object(env, state, argv[0], "activity", &activity);
  if (err < 0) return nullptr;

  java_object_t<"android/view/View"> view;
  err = bare_ndk__read_object(env, state, argv[1], "view", &view);
  if (err < 0) return nullptr;

  auto set_content_view = activity.get_class().get_method<void(java_object_t<"android/view/View">)>("setContentView");

  set_content_view(activity, view);

  return nullptr;
}

static js_value_t *
bare_ndk_activity_resources(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/app/Activity"> activity;
  err = bare_ndk__read_object(env, state, argv[0], "activity", &activity);
  if (err < 0) return nullptr;

  auto get_resources = activity.get_class().get_method<java_object_t<"android/content/res/Resources">()>("getResources");

  return bare_ndk__tag(env, state, get_resources(activity));
}

static js_value_t *
bare_ndk_activity_set_theme(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/app/Activity"> activity;
  err = bare_ndk__read_object(env, state, argv[0], "activity", &activity);
  if (err < 0) return nullptr;

  std::string name;
  err = js_get_value(env, js_string_t(argv[1]), name);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto styles = java_class_t<"android/R$style">(jni, bare_ndk__class<"android/R$style">(jni));

  activity.get_class().get_method<void(int32_t)>("setTheme")(activity, styles.get_static_field<int32_t>(name).get());

  return nullptr;
}

#define BARE_NDK_ACTIVITY_OBJECT(name, type, getter) \
  static js_value_t * \
  bare_ndk_activity_##name(js_env_t *env, js_callback_info_t *info) { \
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
    java_object_t<"android/app/Activity"> activity; \
    err = bare_ndk__read_object(env, state, argv[0], "activity", &activity); \
    if (err < 0) return nullptr; \
\
    return bare_ndk__tag(env, state, activity.get_class().get_method<java_object_t<type>()>(getter)(activity)); \
  }

BARE_NDK_ACTIVITY_OBJECT(theme, "android/content/res/Resources$Theme", "getTheme")
BARE_NDK_ACTIVITY_OBJECT(window, "android/view/Window", "getWindow")
#undef BARE_NDK_ACTIVITY_OBJECT

static js_value_t *
bare_ndk_activity_event_mask(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"to/holepunch/bare/Activity"> activity;
  err = bare_ndk__read_object(env, state, argv[0], "activity", &activity);
  if (err < 0) return nullptr;

  int32_t mask;
  err = js_get_value(env, js_number_t(argv[1]), mask);
  assert(err == 0);

  activity.get_class().get_method<void(int32_t)>("setEvents")(activity, mask);

  return nullptr;
}
