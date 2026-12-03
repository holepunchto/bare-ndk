#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_edit_text_event_text_changed = 1 << 0,
  bare_ndk_edit_text_event_selection_changed = 1 << 1,
  bare_ndk_edit_text_event_focus_changed = 1 << 2,
  bare_ndk_edit_text_event_editor_action = 1 << 3,
};

static void
bare_ndk_edit_text__on_selection(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, int32_t start, int32_t end) {
  bare_ndk__emit(receiver, "selectionChanged", 2, (const double[]) {static_cast<double>(start), static_cast<double>(end)});
}

static void
bare_ndk_edit_text__on_focus(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, bool focused, int32_t direction, java_object_t<"android/graphics/Rect"> previous) {
  bare_ndk__emit_with(receiver, "focusChanged", [&](js_env_t *env, js_value_t **argv) {
    int err;

    err = js_create_int32(env, focused ? 1 : 0, &argv[0]);
    assert(err == 0);

    err = js_create_int32(env, direction, &argv[1]);
    assert(err == 0);

    argv[2] = bare_ndk__rect(env, previous);

    return 3;
  });
}

static void
bare_ndk_edit_text__on_action(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, int32_t action) {
  bare_ndk__emit(receiver, "editorAction", 1, (const double[]) {static_cast<double>(action)});
}

static void
bare_ndk_edit_text__on_text(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, std::string text, int32_t start, int32_t length_before, int32_t length_after) {
  bare_ndk__emit_text(receiver, "textChanged", text, 3, (const int32_t[]) {start, length_before, length_after});
}

static void
bare_ndk_edit_text_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/EditText">(jni, bare_ndk__class<"to/holepunch/bare/ndk/EditText">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_edit_text__on_text>("onText"),
      java_native_method_t<bare_ndk_edit_text__on_selection>("onSelection"),
      java_native_method_t<bare_ndk_edit_text__on_focus>("onFocus"),
      java_native_method_t<bare_ndk_edit_text__on_action>("onAction")
    );
}

static js_value_t *
bare_ndk_edit_text_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"to/holepunch/bare/ndk/EditText">(jni, bare_ndk__class<"to/holepunch/bare/ndk/EditText">(jni));

  return bare_ndk__tag(env, state, init(context));
}

static js_value_t *
bare_ndk_edit_text_event_mask(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"to/holepunch/bare/ndk/EditText"> field;
  err = bare_ndk__read_object(env, state, argv[0], "editText", &field);
  if (err < 0) return nullptr;

  int32_t mask;
  err = js_get_value(env, js_number_t(argv[1]), mask);
  assert(err == 0);

  field.get_class().get_method<void(int32_t)>("setEvents")(field, mask);

  return nullptr;
}

static js_value_t *
bare_ndk_edit_text_hint(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/EditText"> field;
  err = bare_ndk__read_object(env, state, argv[0], "editText", &field);
  if (err < 0) return nullptr;

  if (argc == 1) {
    auto hint = field.get_class().get_method<java_object_t<"java/lang/CharSequence">()>("getHint")(field);

    js_value_t *result;

    if (static_cast<jobject>(hint) == nullptr) {
      err = js_get_null(env, &result);
      assert(err == 0);
    } else {
      js_string_t string;
      err = js_create_string(env, hint.get_class().get_method<std::string()>("toString")(hint), string);
      assert(err == 0);

      result = static_cast<js_value_t *>(string);
    }

    return result;
  }

  std::optional<std::string> hint;
  err = bare_ndk__read_value(env, argv[1], hint);
  if (err < 0) return nullptr;

  JNIEnv *jni = bare_jni_env();

  java_object_t<"java/lang/CharSequence"> text;

  if (hint) text = java_object_t<"java/lang/CharSequence">(jni, java_string_t(jni, *hint));

  field.get_class().get_method<void(java_object_t<"java/lang/CharSequence">)>("setHint")(field, text);

  return nullptr;
}

#define BARE_NDK_EDIT_TEXT_INT(name, getter, setter) \
  static js_value_t * \
  bare_ndk_edit_text_##name(js_env_t *env, js_callback_info_t *info) { \
    int err; \
\
    size_t argc = 2; \
    js_value_t *argv[2]; \
\
    bare_ndk_state_t *state; \
    err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state); \
    assert(err == 0); \
\
    assert(argc == 1 || argc == 2); \
\
    java_object_t<"android/widget/EditText"> field; \
    err = bare_ndk__read_object(env, state, argv[0], "editText", &field); \
    if (err < 0) return nullptr; \
\
    auto type = field.get_class(); \
\
    if (argc == 1) { \
      js_value_t *result; \
      err = js_create_int32(env, type.get_method<int32_t()>(getter)(field), &result); \
      assert(err == 0); \
\
      return result; \
    } \
\
    int32_t value; \
    err = js_get_value(env, js_number_t(argv[1]), value); \
    assert(err == 0); \
\
    type.get_method<void(int32_t)>(setter)(field, value); \
\
    return nullptr; \
  }

BARE_NDK_EDIT_TEXT_INT(input_type, "getInputType", "setInputType")
BARE_NDK_EDIT_TEXT_INT(ime_options, "getImeOptions", "setImeOptions")
BARE_NDK_EDIT_TEXT_INT(hint_text_color, "getCurrentHintTextColor", "setHintTextColor")
#undef BARE_NDK_EDIT_TEXT_INT

#define BARE_NDK_EDIT_TEXT_GETTER(name, getter) \
  static js_value_t * \
  bare_ndk_edit_text_##name(js_env_t *env, js_callback_info_t *info) { \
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
    java_object_t<"android/widget/EditText"> field; \
    err = bare_ndk__read_object(env, state, argv[0], "editText", &field); \
    if (err < 0) return nullptr; \
\
    js_value_t *result; \
    err = js_create_int32(env, field.get_class().get_method<int32_t()>(getter)(field), &result); \
    assert(err == 0); \
\
    return result; \
  }

BARE_NDK_EDIT_TEXT_GETTER(selection_start, "getSelectionStart")
BARE_NDK_EDIT_TEXT_GETTER(selection_end, "getSelectionEnd")
#undef BARE_NDK_EDIT_TEXT_GETTER

static js_value_t *
bare_ndk_edit_text_set_selection(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 2 || argc == 3);

  java_object_t<"android/widget/EditText"> field;
  err = bare_ndk__read_object(env, state, argv[0], "editText", &field);
  if (err < 0) return nullptr;

  int32_t start;
  err = js_get_value(env, js_number_t(argv[1]), start);
  assert(err == 0);

  auto type = field.get_class();

  if (argc == 2) {
    type.get_method<void(int32_t)>("setSelection")(field, start);

    return nullptr;
  }

  int32_t stop;
  err = js_get_value(env, js_number_t(argv[2]), stop);
  assert(err == 0);

  type.get_method<void(int32_t, int32_t)>("setSelection")(field, start, stop);

  return nullptr;
}

// On Android, focus and the soft keyboard are separate. A view can have focus
// with no keyboard, and only an `InputMethodManager` shows one.
static js_value_t *
bare_ndk_edit_text_focus(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 2);

  java_object_t<"android/widget/EditText"> field;
  err = bare_ndk__read_object(env, state, argv[0], "editText", &field);
  if (err < 0) return nullptr;

  bool focused;
  err = js_get_value(env, js_boolean_t(argv[1]), focused);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto view = field.get_class();

  bool granted = false;

  if (focused) {
    granted = view.get_method<bool()>("requestFocus")(field);
  } else {
    view.get_method<void()>("clearFocus")(field);
  }

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto service = context.get_class().get_method<java_object_t<"java/lang/Object">(std::string)>("getSystemService")(
    context, "input_method"
  );

  auto manager = java_object_t<"android/view/inputmethod/InputMethodManager">(jni, service);

  auto methods = java_class_t<"android/view/inputmethod/InputMethodManager">(jni, bare_ndk__class<"android/view/inputmethod/InputMethodManager">(jni));

  if (focused) {
    methods.get_method<bool(java_object_t<"android/view/View">, int32_t)>("showSoftInput")(
      manager, java_object_t<"android/view/View">(jni, field), 0
    );
  } else {
    auto token = view.get_method<java_object_t<"android/os/IBinder">()>("getWindowToken")(field);

    methods.get_method<bool(java_object_t<"android/os/IBinder">, int32_t)>("hideSoftInputFromWindow")(
      manager, token, 0
    );
  }

  js_value_t *result;
  err = js_get_boolean(env, granted, &result);
  assert(err == 0);

  return result;
}
