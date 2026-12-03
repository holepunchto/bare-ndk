#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "bridging.h"

static js_value_t *
bare_ndk_window_set_background_drawable_resource(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/view/Window"> window;
  err = bare_ndk__read_object(env, state, argv[0], "window", &window);
  if (err < 0) return nullptr;

  bool is_name;
  err = js_is_string(env, argv[1], &is_name);
  assert(err == 0);

  int32_t resource;

  if (is_name) {
    std::string name;
    err = js_get_value(env, js_string_t(argv[1]), name);
    assert(err == 0);

    JNIEnv *jni = bare_jni_env();

    auto drawables = java_class_t<"android/R$drawable">(jni, bare_ndk__class<"android/R$drawable">(jni));

    resource = drawables.get_static_field<int32_t>(name).get();
  } else {
    err = js_get_value(env, js_number_t(argv[1]), resource);
    assert(err == 0);
  }

  window.get_class().get_method<void(int32_t)>("setBackgroundDrawableResource")(window, resource);

  return nullptr;
}
