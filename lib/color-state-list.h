#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static js_value_t *
bare_ndk_color_state_list_value_of(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  int32_t color;
  err = js_get_value(env, js_number_t(argv[0]), color);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/content/res/ColorStateList">(jni, bare_ndk__class<"android/content/res/ColorStateList">(jni));

  return bare_ndk__tag(env, state, type.get_static_method<java_object_t<"android/content/res/ColorStateList">(int32_t)>("valueOf")(color));
}

static js_value_t *
bare_ndk_color_state_list_default_color(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/content/res/ColorStateList"> list;
  err = bare_ndk__read_object(env, state, argv[0], "colorStateList", &list);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_int32(env, list.get_class().get_method<int32_t()>("getDefaultColor")(list), &result);
  assert(err == 0);

  return result;
}
