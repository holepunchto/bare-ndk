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

  int32_t resource;
  err = bare_ndk__read_resource<"android/R$drawable">(env, argv[1], &resource);
  if (err < 0) return nullptr;

  window.get_class().get_method<void(int32_t)>("setBackgroundDrawableResource")(window, resource);

  return nullptr;
}
