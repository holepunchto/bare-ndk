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
bare_ndk_text_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  JNIEnv *jni = bare_jni_env();

  auto context = java_object_t<"android/content/Context">(jni, bare_native_activity->clazz);

  auto init = java_class_t<"android/widget/TextView">(jni, bare_ndk__class<"android/widget/TextView">(jni));

  return bare_ndk__tag(env, state, init(context));
}

static js_value_t *
bare_ndk_text_view_text(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  JNIEnv *jni = bare_jni_env();

  // A `String` is returned as a string, and styled text as a tag along with
  // whether it is a builder, which is what an `EditText` keeps.
  if (argc == 1) {
    auto text = view.get_class().get_method<java_object_t<"java/lang/CharSequence">()>("getText")(view);

    bool is_builder = jni->IsInstanceOf(text, bare_ndk__class<"android/text/SpannableStringBuilder">(jni));

    if (is_builder || jni->IsInstanceOf(text, bare_ndk__class<"android/text/SpannedString">(jni))) {
      js_value_t *elements[2] = {bare_ndk__tag(env, state, text)};

      err = js_get_boolean(env, is_builder, &elements[1]);
      assert(err == 0);

      js_value_t *result;
      err = js_create_array_with_elements(env, elements, 2, &result);
      assert(err == 0);

      return result;
    }

    js_string_t result;
    err = js_create_string(env, text.get_class().get_method<std::string()>("toString")(text), result);
    assert(err == 0);

    return static_cast<js_value_t *>(result);
  }

  // `setText` takes a `CharSequence`, so both a string and a builder can be
  // passed.
  bool is_string;
  err = js_is_string(env, argv[1], &is_string);
  assert(err == 0);

  auto setText = view.get_class().get_method<void(java_object_t<"java/lang/CharSequence">)>("setText");

  if (is_string) {
    std::string text;
    err = js_get_value(env, js_string_t(argv[1]), text);
    assert(err == 0);

    setText(view, java_object_t<"java/lang/CharSequence">(jni, java_string_t(jni, text)));
  } else {
    java_object_t<"java/lang/CharSequence"> text;
    err = bare_ndk__read_optional_object(env, state, argv[1], "text", &text);
    if (err < 0) return nullptr;

    setText(view, text);
  }

  return nullptr;
}

// A multiplier of one with nothing added is the spacing of the font, which is
// how the property is reset.
static js_value_t *
bare_ndk_text_view_line_spacing(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 3);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  double add, multiplier;

  err = js_get_value(env, js_number_t(argv[1]), add);
  assert(err == 0);

  err = js_get_value(env, js_number_t(argv[2]), multiplier);
  assert(err == 0);

  view.get_class().get_method<void(float, float)>("setLineSpacing")(
    view, static_cast<float>(add), static_cast<float>(multiplier)
  );

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_line_spacing_extra(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_double(env, view.get_class().get_method<float()>("getLineSpacingExtra")(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_text_view_line_spacing_multiplier(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_double(env, view.get_class().get_method<float()>("getLineSpacingMultiplier")(view), &result);
  assert(err == 0);

  return result;
}

// Android has no way to go back to the line height of the font, so resetting
// sets a line exactly as tall as the paint draws one.
static js_value_t *
bare_ndk_text_view_line_height(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_int32(env, view.get_class().get_method<int32_t()>("getLineHeight")(view), &result);
    assert(err == 0);

    return result;
  }

  auto type = view.get_class();

  double height;
  err = js_get_value(env, js_number_t(argv[1]), height);
  assert(err == 0);

  type.get_method<void(int32_t)>("setLineHeight")(view, static_cast<int32_t>(height));

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_text_size(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 3;
  js_value_t *argv[3];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 3);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  auto type = view.get_class();

  if (argc == 1) {
    js_value_t *result;
    err = js_create_double(env, type.get_method<float()>("getTextSize")(view), &result);
    assert(err == 0);

    return result;
  }

  int32_t unit;
  err = js_get_value(env, js_number_t(argv[1]), unit);
  assert(err == 0);

  double size;
  err = js_get_value(env, js_number_t(argv[2]), size);
  assert(err == 0);

  type.get_method<void(int32_t, float)>("setTextSize")(view, unit, static_cast<float>(size));

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_text_color(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  auto type = view.get_class();

  if (argc == 1) {
    js_value_t *result;
    err = js_create_int32(env, type.get_method<int32_t()>("getCurrentTextColor")(view), &result);
    assert(err == 0);

    return result;
  }

  int32_t color;
  err = js_get_value(env, js_number_t(argv[1]), color);
  assert(err == 0);

  type.get_method<void(int32_t)>("setTextColor")(view, color);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_typeface(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  auto type = view.get_class();

  if (argc == 1) {
    return bare_ndk__tag_or_null(env, state, type.get_method<java_object_t<"android/graphics/Typeface">()>("getTypeface")(view));
  }

  java_object_t<"android/graphics/Typeface"> typeface;
  err = bare_ndk__read_optional_object(env, state, argv[1], "typeface", &typeface);
  if (err < 0) return nullptr;

  type.get_method<void(java_object_t<"android/graphics/Typeface">)>("setTypeface")(view, typeface);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_gravity(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_int32(env, view.get_class().get_method<int32_t()>("getGravity")(view), &result);
    assert(err == 0);

    return result;
  }

  int32_t gravity;
  err = js_get_value(env, js_number_t(argv[1]), gravity);
  assert(err == 0);

  view.get_class().get_method<void(int32_t)>("setGravity")(view, gravity);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_justification_mode(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_int32(env, view.get_class().get_method<int32_t()>("getJustificationMode")(view), &result);
    assert(err == 0);

    return result;
  }

  int32_t mode;
  err = js_get_value(env, js_number_t(argv[1]), mode);
  assert(err == 0);

  view.get_class().get_method<void(int32_t)>("setJustificationMode")(view, mode);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_max_lines(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    js_value_t *result;
    err = js_create_int32(env, view.get_class().get_method<int32_t()>("getMaxLines")(view), &result);
    assert(err == 0);

    return result;
  }

  int32_t lines;
  err = js_get_value(env, js_number_t(argv[1]), lines);
  assert(err == 0);

  view.get_class().get_method<void(int32_t)>("setMaxLines")(view, lines);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_ellipsize(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  if (argc == 1) {
    auto truncation = view.get_class().get_method<java_object_t<"android/text/TextUtils$TruncateAt">()>("getEllipsize")(view);

    js_value_t *result;

    if (static_cast<jobject>(truncation) == nullptr) {
      err = js_get_null(env, &result);
      assert(err == 0);
    } else {
      js_string_t name;
      err = js_create_string(env, truncation.get_class().get_method<std::string()>("name")(truncation), name);
      assert(err == 0);

      result = static_cast<js_value_t *>(name);
    }

    return result;
  }

  JNIEnv *jni = bare_jni_env();

  auto set = view.get_class().get_method<void(java_object_t<"android/text/TextUtils$TruncateAt">)>("setEllipsize");

  std::optional<std::string> name;
  err = bare_ndk__read_value(env, argv[1], name);
  if (err < 0) return nullptr;

  java_object_t<"android/text/TextUtils$TruncateAt"> constant;

  if (name) {
    err = bare_ndk__static_field<java_object_t<"android/text/TextUtils$TruncateAt">, "android/text/TextUtils$TruncateAt">(env, *name, &constant);
    if (err < 0) return nullptr;
  }

  set(view, constant);

  return nullptr;
}

static js_value_t *
bare_ndk_text_view_line_count(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1);

  java_object_t<"android/widget/TextView"> view;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &view);
  if (err < 0) return nullptr;

  js_value_t *result;
  err = js_create_int32(env, view.get_class().get_method<int32_t()>("getLineCount")(view), &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_ndk_text_view_hint(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &state);
  assert(err == 0);

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, nullptr, nullptr);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<"android/widget/TextView"> field;
  err = bare_ndk__read_object(env, state, argv[0], "textView", &field);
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

#define BARE_NDK_TEXT_VIEW_INT(name, getter, setter) \
  static js_value_t * \
  bare_ndk_text_view_##name(js_env_t *env, js_callback_info_t *info) { \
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
    java_object_t<"android/widget/TextView"> field; \
    err = bare_ndk__read_object(env, state, argv[0], "textView", &field); \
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

BARE_NDK_TEXT_VIEW_INT(input_type, "getInputType", "setInputType")
BARE_NDK_TEXT_VIEW_INT(ime_options, "getImeOptions", "setImeOptions")
BARE_NDK_TEXT_VIEW_INT(hint_text_color, "getCurrentHintTextColor", "setHintTextColor")
#undef BARE_NDK_TEXT_VIEW_INT

#define BARE_NDK_TEXT_VIEW_GETTER(name, getter) \
  static js_value_t * \
  bare_ndk_text_view_##name(js_env_t *env, js_callback_info_t *info) { \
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
    java_object_t<"android/widget/TextView"> field; \
    err = bare_ndk__read_object(env, state, argv[0], "textView", &field); \
    if (err < 0) return nullptr; \
\
    js_value_t *result; \
    err = js_create_int32(env, field.get_class().get_method<int32_t()>(getter)(field), &result); \
    assert(err == 0); \
\
    return result; \
  }

BARE_NDK_TEXT_VIEW_GETTER(selection_start, "getSelectionStart")
BARE_NDK_TEXT_VIEW_GETTER(selection_end, "getSelectionEnd")
#undef BARE_NDK_TEXT_VIEW_GETTER
