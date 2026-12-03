#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "activity.h"
#include "bridging.h"

static js_value_t *
bare_ndk_web_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"android/webkit/WebView">(jni);

  auto web_view = init(context);

  return bare_ndk__tag(env, state, web_view);
}

static js_value_t *
bare_ndk_web_view_set_web_contents_debugging_enabled(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  bool enabled;
  err = js_get_value(env, js_boolean_t(argv[0]), enabled);
  assert(err == 0);

  auto init = java_class_t<"android/webkit/WebView">(bare_jni_env());

  auto set_debugging_enabled = init.get_static_method<void(bool)>("setWebContentsDebuggingEnabled");

  set_debugging_enabled(enabled);

  return nullptr;
}

static js_value_t *
bare_ndk_web_view_settings(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/webkit/WebView"> web_view;
  err = bare_ndk__read_object(env, state, argv[0], "webView", &web_view);
  if (err < 0) return nullptr;

  auto get_settings = web_view.get_class().get_method<java_object_t<"android/webkit/WebSettings">()>("getSettings");

  return bare_ndk__tag(env, state, get_settings(web_view));
}

static js_value_t *
bare_ndk_web_view_load_url(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/webkit/WebView"> web_view;
  err = bare_ndk__read_object(env, state, argv[0], "webView", &web_view);
  if (err < 0) return nullptr;

  std::string url;
  err = js_get_value(env, js_string_t(argv[1]), url);
  assert(err == 0);

  auto load_url = web_view.get_class().get_method<void(std::string)>("loadUrl");

  load_url(web_view, url);

  return nullptr;
}

static js_value_t *
bare_ndk_web_view_load_data(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 4;
  js_value_t *argv[4];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 4);

  java_object_t<"android/webkit/WebView"> web_view;
  err = bare_ndk__read_object(env, state, argv[0], "webView", &web_view);
  if (err < 0) return nullptr;

  std::string data;
  err = js_get_value(env, js_string_t(argv[1]), data);
  assert(err == 0);

  java_object_t<"java/lang/String"> mime_type;
  err = bare_ndk__read_optional_string(env, argv[2], &mime_type);
  if (err < 0) return nullptr;

  java_object_t<"java/lang/String"> encoding;
  err = bare_ndk__read_optional_string(env, argv[3], &encoding);
  if (err < 0) return nullptr;

  auto load_data = web_view.get_class().get_method<void(std::string, java_object_t<"java/lang/String">, java_object_t<"java/lang/String">)>("loadData");

  load_data(web_view, data, mime_type, encoding);

  return nullptr;
}

static js_value_t *
bare_ndk_web_view_load_data_with_base_url(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 6;
  js_value_t *argv[6];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 6);

  java_object_t<"android/webkit/WebView"> web_view;
  err = bare_ndk__read_object(env, state, argv[0], "webView", &web_view);
  if (err < 0) return nullptr;

  java_object_t<"java/lang/String"> base_url;
  err = bare_ndk__read_optional_string(env, argv[1], &base_url);
  if (err < 0) return nullptr;

  std::string data;
  err = js_get_value(env, js_string_t(argv[2]), data);
  assert(err == 0);

  java_object_t<"java/lang/String"> mime_type;
  err = bare_ndk__read_optional_string(env, argv[3], &mime_type);
  if (err < 0) return nullptr;

  java_object_t<"java/lang/String"> encoding;
  err = bare_ndk__read_optional_string(env, argv[4], &encoding);
  if (err < 0) return nullptr;

  java_object_t<"java/lang/String"> history_url;
  err = bare_ndk__read_optional_string(env, argv[5], &history_url);
  if (err < 0) return nullptr;

  using string_t = java_object_t<"java/lang/String">;

  auto load_data = web_view.get_class().get_method<void(string_t, std::string, string_t, string_t, string_t)>("loadDataWithBaseURL");

  load_data(web_view, base_url, data, mime_type, encoding, history_url);

  return nullptr;
}
