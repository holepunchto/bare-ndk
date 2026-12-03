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
bare_ndk_ui_mode_manager_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto service = context.get_class().get_method<java_object_t<"java/lang/Object">(std::string)>("getSystemService")(
    context, "uimode"
  );

  return bare_ndk__tag(env, state, java_object_t<"android/app/UiModeManager">(jni, service));
}

static js_value_t *
bare_ndk_ui_mode_manager_set_application_night_mode(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/app/UiModeManager"> manager;
  err = bare_ndk__read_object(env, state, argv[0], "uiModeManager", &manager);
  if (err < 0) return nullptr;

  int32_t mode;
  err = js_get_value(env, js_number_t(argv[1]), mode);
  assert(err == 0);

  manager.get_class().get_method<void(int32_t)>("setApplicationNightMode")(manager, mode);

  return nullptr;
}

static int32_t
bare_ndk__ui_mode_manager_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/app/UiModeManager">(jni, bare_ndk__class<"android/app/UiModeManager">(jni));

  return type.get_static_field<int32_t>(name).get();
}
