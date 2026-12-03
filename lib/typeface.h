#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "bridging.h"

static js_value_t *
bare_ndk_typeface_create(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  bool has_family;
  err = js_is_string(env, argv[0], &has_family);
  assert(err == 0);

  std::string name;

  if (has_family) {
    err = js_get_value(env, js_string_t(argv[0]), name);
    assert(err == 0);
  }

  int32_t style;
  err = js_get_value(env, js_number_t(argv[1]), style);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  java_object_t<"java/lang/String"> family;

  if (has_family) family = java_object_t<"java/lang/String">(jni, java_string_t(jni, name));

  auto typefaces = java_class_t<"android/graphics/Typeface">(jni, bare_ndk__class<"android/graphics/Typeface">(jni));

  auto create = typefaces.get_static_method<java_object_t<"android/graphics/Typeface">(java_object_t<"java/lang/String">, int32_t)>("create");

  return bare_ndk__tag(env, state, create(family, style));
}

static js_value_t *
bare_ndk_typeface_create_from_typeface(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2 || argc == 3);

  java_object_t<"android/graphics/Typeface"> family;
  err = bare_ndk__read_optional_object(env, state, argv[0], "family", &family);
  if (err < 0) return nullptr;

  // With two arguments the number is one of the four styles, and with three it
  // is a weight.
  int32_t style;
  err = js_get_value(env, js_number_t(argv[1]), style);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto typefaces = java_class_t<"android/graphics/Typeface">(jni, bare_ndk__class<"android/graphics/Typeface">(jni));

  if (argc == 2) {
    auto create = typefaces.get_static_method<java_object_t<"android/graphics/Typeface">(java_object_t<"android/graphics/Typeface">, int32_t)>("create");

    return bare_ndk__tag(env, state, create(family, style));
  }

  bool italic;
  err = js_get_value(env, js_boolean_t(argv[2]), italic);
  assert(err == 0);

  auto create = typefaces.get_static_method<java_object_t<"android/graphics/Typeface">(java_object_t<"android/graphics/Typeface">, int32_t, bool)>("create");

  return bare_ndk__tag(env, state, create(family, style, italic));
}
