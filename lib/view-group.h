#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static js_value_t *
bare_ndk_view_group_add_view(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 3);

  java_object_t<"android/view/ViewGroup"> group;
  err = bare_ndk__read_object(env, state, argv[0], "group", &group);
  if (err < 0) return nullptr;

  java_object_t<"android/view/View"> child;
  err = bare_ndk__read_object(env, state, argv[1], "child", &child);
  if (err < 0) return nullptr;

  int32_t index;
  err = js_get_value(env, js_number_t(argv[2]), index);
  assert(err == 0);

  auto add_view = group.get_class().get_method<void(java_object_t<"android/view/View">, int32_t)>("addView");

  add_view(group, child, index);

  return nullptr;
}

static js_value_t *
bare_ndk_view_group_remove_view(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/view/ViewGroup"> group;
  err = bare_ndk__read_object(env, state, argv[0], "group", &group);
  if (err < 0) return nullptr;

  java_object_t<"android/view/View"> child;
  err = bare_ndk__read_object(env, state, argv[1], "child", &child);
  if (err < 0) return nullptr;

  auto remove_view = group.get_class().get_method<void(java_object_t<"android/view/View">)>("removeView");

  remove_view(group, child);

  return nullptr;
}

static js_value_t *
bare_ndk_view_group_clip_children(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/view/ViewGroup"> group;
  err = bare_ndk__read_object(env, state, argv[0], "group", &group);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_get_boolean(env, group.get_class().get_method<bool()>("getClipChildren")(group), &result);
    assert(err == 0);

    return result;
  }

  bool clip;
  err = js_get_value(env, js_boolean_t(argv[1]), clip);
  assert(err == 0);

  group.get_class().get_method<void(bool)>("setClipChildren")(group, clip);

  return nullptr;
}
