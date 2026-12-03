#pragma once

#include <assert.h>
#include <initializer_list>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>
#include <vector>

#include "java.h"
#include "state.h"

// A Java object passes to and from JavaScript as its tag in the registry, and a
// null object as `null`, as any Java reference may be null. A tag that is
// unknown or of the wrong class is thrown as an error before the binding runs.
template <java_class_name_t N>
struct bare_ndk__tag_info_t {
  using type = js_value_t *;

  static constexpr auto signature = js_number;

  template <js_type_options_t options>
  static int
  marshall(js_env_t *env, java_object_t<N> &value, js_value_t *&result) {
    if (static_cast<jobject>(value) == nullptr) return js_get_null(env, &result);

    return js_create_uint32(env, bare_jni_tag(bare_ndk__state(env)->registry, value), &result);
  }

  template <js_type_options_t options>
  static int
  unmarshall(js_env_t *env, js_value_t *value, java_object_t<N> &result) {
    int err;

    JNIEnv *jni = bare_jni_env();

    bool is_null;
    err = js_is_null(env, value, &is_null);
    if (err < 0) return err;

    if (is_null) {
      result = java_object_t<N>(jni, nullptr);

      return 0;
    }

    jobject object;
    err = bare_jni_read_type(env, bare_ndk__state(env)->registry, value, "object", bare_ndk__class<N>(jni), &object);
    if (err < 0) return js_pending_exception;

    result = java_object_t<N>(jni, object);

    return 0;
  }
};

template <java_class_name_t N>
struct js_type_info_t<java_object_t<N>> : bare_ndk__tag_info_t<N> {};

// A `String` crosses as a JavaScript string, and any other `CharSequence` as a
// tag, so a string can be passed wherever Android takes a `CharSequence`. The
// text is copied as UTF-16, which both sides use, so nothing is lost on the way.
template <>
struct js_type_info_t<java_object_t<"java/lang/CharSequence">> {
  using char_sequence_t = java_object_t<"java/lang/CharSequence">;

  using type = js_value_t *;

  static constexpr auto signature = js_object;

  template <js_type_options_t options>
  static int
  marshall(js_env_t *env, char_sequence_t &value, js_value_t *&result) {
    int err;

    JNIEnv *jni = bare_jni_env();

    if (static_cast<jobject>(value) == nullptr || !jni->IsInstanceOf(value, bare_ndk__class<"java/lang/String">(jni))) {
      return bare_ndk__tag_info_t<"java/lang/CharSequence">::marshall<options>(env, value, result);
    }

    auto string = static_cast<jstring>(static_cast<jobject>(value));

    const jchar *chars = jni->GetStringChars(string, nullptr);

    err = js_create_string_utf16le(env, reinterpret_cast<const utf16_t *>(chars), jni->GetStringLength(string), &result);

    jni->ReleaseStringChars(string, chars);

    return err;
  }

  template <js_type_options_t options>
  static int
  unmarshall(js_env_t *env, js_value_t *value, char_sequence_t &result) {
    int err;

    js_value_type_t type;
    err = js_typeof(env, value, &type);
    if (err < 0) return err;

    if (type != js_string) {
      return bare_ndk__tag_info_t<"java/lang/CharSequence">::unmarshall<options>(env, value, result);
    }

    size_t len;
    err = js_get_value_string_utf16le(env, value, nullptr, 0, &len);
    if (err < 0) return err;

    std::vector<utf16_t> chars(len);

    // An empty vector has no data, and a null buffer asks for the length.
    if (len > 0) {
      err = js_get_value_string_utf16le(env, value, chars.data(), len, nullptr);
      if (err < 0) return err;
    }

    JNIEnv *jni = bare_jni_env();

    result = char_sequence_t(jni, jni->NewString(reinterpret_cast<const jchar *>(chars.data()), jsize(len)));

    return 0;
  }
};

// Copies the fields `names` of type `T` of an object to a plain object.
template <typename T, java_class_name_t N>
static void
bare_ndk__copy_fields(js_env_t *env, java_object_t<N> &object, js_object_t &result, std::initializer_list<const char *> names) {
  int err;

  auto type = object.get_class();

  for (auto name : names) {
    err = js_set_property(env, result, name, object.get(type.template get_field<T>(name)));
    assert(err == 0);
  }
}

// A Java object that only holds values, such as a `Rect`, crosses to JavaScript
// as a plain object with the fields that `copy` copies, or `null`.
template <java_class_name_t N>
struct bare_ndk__plain_object_t {};

template <java_class_name_t N>
concept bare_ndk__is_plain_object = requires { &bare_ndk__plain_object_t<N>::copy; };

template <>
struct bare_ndk__plain_object_t<"android/graphics/Rect"> {
  static void
  copy(js_env_t *env, java_object_t<"android/graphics/Rect"> &rect, js_object_t &result) {
    bare_ndk__copy_fields<int32_t>(env, rect, result, {"left", "top", "right", "bottom"});
  }
};

template <>
struct bare_ndk__plain_object_t<"android/graphics/Insets"> {
  static void
  copy(js_env_t *env, java_object_t<"android/graphics/Insets"> &insets, js_object_t &result) {
    bare_ndk__copy_fields<int32_t>(env, insets, result, {"top", "right", "bottom", "left"});
  }
};

template <>
struct bare_ndk__plain_object_t<"android/content/res/Configuration"> {
  static void
  copy(js_env_t *env, java_object_t<"android/content/res/Configuration"> &configuration, js_object_t &result) {
    bare_ndk__copy_fields<int32_t>(env, configuration, result, {"uiMode", "orientation", "densityDpi", "screenWidthDp", "screenHeightDp", "smallestScreenWidthDp"});
    bare_ndk__copy_fields<float>(env, configuration, result, {"fontScale"});
  }
};

template <>
struct bare_ndk__plain_object_t<"android/util/DisplayMetrics"> {
  static void
  copy(js_env_t *env, java_object_t<"android/util/DisplayMetrics"> &metrics, js_object_t &result) {
    bare_ndk__copy_fields<float>(env, metrics, result, {"density", "scaledDensity", "xdpi", "ydpi"});
    bare_ndk__copy_fields<int32_t>(env, metrics, result, {"densityDpi", "widthPixels", "heightPixels"});
  }
};

template <>
struct bare_ndk__plain_object_t<"android/util/TypedValue"> {
  static void
  copy(js_env_t *env, java_object_t<"android/util/TypedValue"> &value, js_object_t &result) {
    bare_ndk__copy_fields<int32_t>(env, value, result, {"type", "data", "resourceId"});
  }
};

template <java_class_name_t N>
  requires bare_ndk__is_plain_object<N>
struct js_type_info_t<java_object_t<N>> {
  using type = js_value_t *;

  static constexpr auto signature = js_object;

  template <js_type_options_t options>
  static int
  marshall(js_env_t *env, java_object_t<N> &value, js_value_t *&result) {
    int err;

    if (static_cast<jobject>(value) == nullptr) return js_get_null(env, &result);

    js_object_t object;
    err = js_create_object(env, object);
    if (err < 0) return err;

    bare_ndk__plain_object_t<N>::copy(env, value, object);

    result = static_cast<js_value_t *>(object);

    return 0;
  }
};
