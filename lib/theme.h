#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "bridging.h"

static js_value_t *
bare_ndk_theme_rebase(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/content/res/Resources$Theme"> theme;
  err = bare_ndk__read_object(env, state, argv[0], "theme", &theme);
  if (err < 0) return nullptr;

  theme.get_class().get_method<void()>("rebase")(theme);

  return nullptr;
}

static js_value_t *
bare_ndk_theme_resolve_attribute(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 3);

  java_object_t<"android/content/res/Resources$Theme"> theme;
  err = bare_ndk__read_object(env, state, argv[0], "theme", &theme);
  if (err < 0) return nullptr;

  std::string name;
  err = js_get_value(env, js_string_t(argv[1]), name);
  assert(err == 0);

  bool resolve_refs;
  err = js_get_value(env, js_boolean_t(argv[2]), resolve_refs);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  // The attribute's number is read from the platform's `R`, because a wrong
  // number written here would quietly resolve to a different attribute.
  auto attributes = java_class_t<"android/R$attr">(jni, bare_ndk__class<"android/R$attr">(jni));

  auto attribute = attributes.get_static_field<int32_t>(name).get();

  auto value = java_class_t<"android/util/TypedValue">(jni, bare_ndk__class<"android/util/TypedValue">(jni))();

  auto resolve = theme.get_class().get_method<bool(int32_t, java_object_t<"android/util/TypedValue">, bool)>("resolveAttribute");

  js_value_t *result;

  if (!resolve(theme, attribute, value, resolve_refs)) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  err = js_create_object(env, &result);
  assert(err == 0);

  auto type = value.get_class();

#define V(name) \
  { \
    js_value_t *field; \
    err = js_create_int32(env, value.get(type.get_field<int32_t>(name)), &field); \
    assert(err == 0); \
    err = js_set_named_property(env, result, name, field); \
    assert(err == 0); \
  }
  V("type")
  V("data")
  V("resourceId")
#undef V

  return result;
}
