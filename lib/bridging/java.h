#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>
#include <optional>
#include <string>
#include <variant>

#include <android/native_activity.h>

#include "registry.h"

extern ANativeActivity *bare_native_activity;

// `FindClass` cannot see the app's own classes from native code, so every class
// comes from the class loader of the activity thread. Each instantiation looks
// a class up once.
template <java_class_name_t N>
static jclass
bare_ndk__class(JNIEnv *env) {
  static jclass resolved = nullptr;

  if (resolved == nullptr) {
    auto loader = java_thread_t::current_thread(env).get_context_class_loader();

    resolved = static_cast<jclass>(env->NewGlobalRef(loader.load_class<N>()));
  }

  return resolved;
}

template <java_class_name_t N>
static java_class_t<N>
bare_ndk__type() {
  JNIEnv *jni = bare_jni_env();

  return java_class_t<N>(jni, bare_ndk__class<N>(jni));
}

static java_object_t<"android/content/Context">
bare_ndk__context() {
  return java_object_t<"android/content/Context">(bare_jni_env(), bare_native_activity->clazz);
}

// A string where Android takes a `CharSequence`.
static java_object_t<"java/lang/CharSequence">
bare_ndk__char_sequence(const std::optional<std::string> &value) {
  if (!value) return java_object_t<"java/lang/CharSequence">(bare_jni_env(), nullptr);

  return java_object_t<"java/lang/CharSequence">(java_string_t(bare_jni_env(), *value));
}

// Looks up a static field by a name that the caller gave. A name that Java does
// not have is thrown as a `TypeError`, as a `NoSuchFieldError` maps to one.
template <typename T, java_class_name_t N>
static T
bare_ndk__static_field(const std::string &name) {
  return bare_ndk__type<N>().template get_static_field<T>(name).get();
}

// An enum value crosses as the name of its constant.
template <java_class_name_t E>
static java_object_t<E>
bare_ndk__enum(const std::string &name) {
  return bare_ndk__static_field<java_object_t<E>, E>(name);
}

template <java_class_name_t E>
static std::string
bare_ndk__enum_name(java_object_t<E> value) {
  return value.get_class().template get_method<std::string()>("name")(value);
}

// A resource, given either by its field name in `R` or by an id that Android
// returned.
template <java_class_name_t N>
static int32_t
bare_ndk__resource(const std::variant<std::string, int32_t> &value) {
  if (auto name = std::get_if<std::string>(&value)) return bare_ndk__static_field<int32_t, N>(*name);

  return std::get<int32_t>(value);
}
