#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "bridging.h"

static js_value_t *
bare_ndk_char_sequence_length(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"java/lang/CharSequence"> text;
  err = bare_ndk__read_object(env, state, argv[0], "text", &text);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_int32(env, text.get_class().get_method<int32_t()>("length")(text), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_char_sequence_to_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"java/lang/CharSequence"> text;
  err = bare_ndk__read_object(env, state, argv[0], "text", &text);
  if (err < 0) return nullptr;

  js_string_t result;
  err = js_create_string(env, text.get_class().get_method<std::string()>("toString")(text), result);
  assert(err == 0);

  return static_cast<js_value_t *>(result);
}
