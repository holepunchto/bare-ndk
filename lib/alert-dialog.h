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
  bare_ndk__emit(dialog, "click", which);
}

static void
bare_ndk_alert_dialog__on_cancel(java_env_t env, java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder"> receiver, java_object_t<"android/content/DialogInterface"> dialog) {
  bare_ndk__emit(dialog, "cancel");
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

using bare_ndk_alert_dialog_builder_t = java_object_t<"to/holepunch/bare/ndk/AlertDialogBuilder">;

template <java_class_name_t M>
static void
bare_ndk_alert_dialog_builder__set_text(js_env_t *env, bare_ndk_alert_dialog_builder_t builder, std::optional<std::string> text) {
  builder.get_class().get_method<java_object_t<"android/app/AlertDialog$Builder">(java_object_t<"java/lang/CharSequence">)>(M)(builder, bare_ndk__char_sequence(text));
}

// The builder is the listener of every button.
template <java_class_name_t M>
static void
bare_ndk_alert_dialog_builder__set_button(js_env_t *env, bare_ndk_alert_dialog_builder_t builder, std::optional<std::string> text) {
  using listener_t = java_object_t<"android/content/DialogInterface$OnClickListener">;

  builder.get_class().get_method<java_object_t<"android/app/AlertDialog$Builder">(java_object_t<"java/lang/CharSequence">, listener_t)>(M)(builder, bare_ndk__char_sequence(text), listener_t(builder));
}

static void
bare_ndk_alert_dialog_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("alertDialogBuilderInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/AlertDialogBuilder">)
  BARE_NDK_EXPORT("alertDialogBuilderSetTitle", bare_ndk_alert_dialog_builder__set_text<"setTitle">)
  BARE_NDK_EXPORT("alertDialogBuilderSetMessage", bare_ndk_alert_dialog_builder__set_text<"setMessage">)
  BARE_NDK_EXPORT("alertDialogBuilderSetPositiveButton", bare_ndk_alert_dialog_builder__set_button<"setPositiveButton">)
  BARE_NDK_EXPORT("alertDialogBuilderSetNegativeButton", bare_ndk_alert_dialog_builder__set_button<"setNegativeButton">)
  BARE_NDK_EXPORT("alertDialogBuilderSetNeutralButton", bare_ndk_alert_dialog_builder__set_button<"setNeutralButton">)
  BARE_NDK_EXPORT("alertDialogBuilderCreate", bare_ndk__method<"android/app/AlertDialog$Builder", "create", java_object_t<"android/app/AlertDialog">()>)
  BARE_NDK_EXPORT("alertDialogShow", bare_ndk__method<"android/app/Dialog", "show", void()>)
  BARE_NDK_EXPORT("alertDialogCancel", bare_ndk__method<"android/app/Dialog", "cancel", void()>)
  BARE_NDK_EXPORT("alertDialogDismiss", bare_ndk__method<"android/app/Dialog", "dismiss", void()>)
  BARE_NDK_EXPORT("alertDialogEventMask", bare_ndk__static_method<"to/holepunch/bare/ndk/AlertDialogBuilder", "setEvents", void(java_object_t<"android/content/DialogInterface">, int32_t)>)

  BARE_NDK_CONSTANT("ALERT_DIALOG_EVENT_CLICK", bare_ndk_alert_dialog_event_click)
  BARE_NDK_CONSTANT("ALERT_DIALOG_EVENT_CANCEL", bare_ndk_alert_dialog_event_cancel)
  BARE_NDK_CONSTANT("DIALOG_INTERFACE_BUTTON_POSITIVE", bare_ndk__dialog_interface_constant("BUTTON_POSITIVE"))
  BARE_NDK_CONSTANT("DIALOG_INTERFACE_BUTTON_NEGATIVE", bare_ndk__dialog_interface_constant("BUTTON_NEGATIVE"))
  BARE_NDK_CONSTANT("DIALOG_INTERFACE_BUTTON_NEUTRAL", bare_ndk__dialog_interface_constant("BUTTON_NEUTRAL"))
}
