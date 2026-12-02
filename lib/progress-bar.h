#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

static js_value_t *
bare_ndk_progress_bar_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"android/widget/ProgressBar">(jni, bare_ndk__class<"android/widget/ProgressBar">(jni));

  return bare_ndk__tag(env, state, init(context));
}

static js_value_t *
bare_ndk_progress_bar_indeterminate(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/ProgressBar"> bar;
  err = bare_ndk__read_object(env, state, argv[0], "progressBar", &bar);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_get_boolean(env, bar.get_class().get_method<bool()>("isIndeterminate")(bar), &result);
    assert(err == 0);

    return result;
  }

  bool indeterminate;
  err = js_get_value(env, js_boolean_t(argv[1]), indeterminate);
  assert(err == 0);

  bar.get_class().get_method<void(bool)>("setIndeterminate")(bar, indeterminate);

  return nullptr;
}

#define BARE_NDK_PROGRESS_BAR_OBJECT(name, type, getter, setter) \
  static js_value_t * \
  bare_ndk_progress_bar_##name(js_env_t *env, js_callback_info_t *info) { \
    return bare_ndk__object_property<"android/widget/ProgressBar", type>(env, info, getter, setter); \
  }

BARE_NDK_PROGRESS_BAR_OBJECT(indeterminate_drawable, "android/graphics/drawable/Drawable", "getIndeterminateDrawable", "setIndeterminateDrawable")
BARE_NDK_PROGRESS_BAR_OBJECT(indeterminate_tint_list, "android/content/res/ColorStateList", "getIndeterminateTintList", "setIndeterminateTintList")
#undef BARE_NDK_PROGRESS_BAR_OBJECT
