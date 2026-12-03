#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_alert_dialog_event_click = 1 << 0,
  bare_ndk_alert_dialog_event_cancel = 1 << 1,
};

static void
bare_ndk_alert_dialog__on_click(java_env_t env, java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder"> receiver, java_object_t<"android/content/DialogInterface"> dialog, int32_t which) {
  bare_ndk__emit(dialog, "click", 1, (const double[]) {double(which)});
}

static void
bare_ndk_alert_dialog__on_cancel(java_env_t env, java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder"> receiver, java_object_t<"android/content/DialogInterface"> dialog) {
  bare_ndk__emit(dialog, "cancel", 0, nullptr);
}

static void
bare_ndk_alert_dialog_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni, bare_ndk__class<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_alert_dialog__on_click>("onDialogClick"),
      java_native_method_t<bare_ndk_alert_dialog__on_cancel>("onDialogCancel")
    );
}

static int32_t
bare_ndk__dialog_interface_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/content/DialogInterface">(jni, bare_ndk__class<"android/content/DialogInterface">(jni));

  return type.get_static_field<int32_t>(name).get();
}

static js_value_t *
bare_ndk_alert_dialog_builder_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni, bare_ndk__class<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni));

  return bare_ndk__tag(env, state, init(context));
}

// Calls a setter of the builder that takes text, and passes the builder as the
// listener to the setters of buttons.
static js_value_t *
bare_ndk_alert_dialog_builder__set(js_env_t *env, js_callback_info_t *info, const char *method, bool button) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder"> builder;
  err = bare_ndk__read_object(env, state, argv[0], "builder", &builder);
  if (err < 0) return nullptr;

  std::optional<std::string> text;
  err = bare_ndk__read_value(env, argv[1], text);
  if (err < 0) return nullptr;

  JNIEnv *jni = bare_jni_env();

  java_object_t<"java/lang/CharSequence"> value;

  if (text) value = java_object_t<"java/lang/CharSequence">(jni, java_string_t(jni, *text));

  if (button) {
    builder.get_class().get_method<java_object_t<"android/app/AlertDialog$Builder">(java_object_t<"java/lang/CharSequence">, java_object_t<"android/content/DialogInterface$OnClickListener">)>(method)(
      builder, value, java_object_t<"android/content/DialogInterface$OnClickListener">(jni, builder)
    );
  } else {
    builder.get_class().get_method<java_object_t<"android/app/AlertDialog$Builder">(java_object_t<"java/lang/CharSequence">)>(method)(builder, value);
  }

  return nullptr;
}

#define V(name, method, button) \
  static js_value_t * \
  bare_ndk_alert_dialog_builder_##name(js_env_t *env, js_callback_info_t *info) { \
    return bare_ndk_alert_dialog_builder__set(env, info, method, button); \
  }

V(set_title, "setTitle", false)
V(set_message, "setMessage", false)
V(set_positive_button, "setPositiveButton", true)
V(set_negative_button, "setNegativeButton", true)
V(set_neutral_button, "setNeutralButton", true)
#undef V

static js_value_t *
bare_ndk_alert_dialog_builder_create(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder"> builder;
  err = bare_ndk__read_object(env, state, argv[0], "builder", &builder);
  if (err < 0) return nullptr;

  return bare_ndk__tag(env, state, builder.get_class().get_method<java_object_t<"android/app/AlertDialog">()>("create")(builder));
}

#define V(name, method) \
  static js_value_t * \
  bare_ndk_alert_dialog_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 1; \
    js_value_t *argv[1]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1); \
\
    java_object_t<"android/app/AlertDialog"> dialog; \
    err = bare_ndk__read_object(env, state, argv[0], "dialog", &dialog); \
    if (err < 0) return nullptr; \
\
    dialog.get_class().get_method<void()>(method)(dialog); \
\
    return nullptr; \
  }

V(show, "show")
V(cancel, "cancel")
V(dismiss, "dismiss")
#undef V

static js_value_t *
bare_ndk_alert_dialog_event_mask(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/content/DialogInterface"> dialog;
  err = bare_ndk__read_object(env, state, argv[0], "dialog", &dialog);
  if (err < 0) return nullptr;

  int32_t mask;
  err = js_get_value(env, js_number_t(argv[1]), mask);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto builders = java_class_t<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni, bare_ndk__class<"to/holepunch/bare/ndk/AlertDialogBuilder">(jni));

  builders.get_static_method<void(java_object_t<"android/content/DialogInterface">, int32_t)>("setEvents")(dialog, mask);

  return nullptr;
}
