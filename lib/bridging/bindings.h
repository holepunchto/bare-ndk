#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "java.h"
#include "objects.h"

// Values are always checked, so an argument of the wrong type is thrown as a
// `TypeError` rather than read as something else.
static constexpr js_function_options_t bare_ndk__function_options = [] {
  js_function_options_t options;
  options.checked = true;
  return options;
}();

// A view, or another object that Android makes from a `Context`, made from the
// activity.
template <java_class_name_t C>
static java_object_t<C>
bare_ndk__new_with_context(js_env_t *) {
  return bare_ndk__type<C>()(bare_ndk__context());
}

// A system service, which the activity already has.
template <java_class_name_t C, java_class_name_t name>
static java_object_t<C>
bare_ndk__system_service(js_env_t *) {
  auto context = bare_ndk__context();

  auto service = context.get_class().template get_method<java_object_t<"java/lang/Object">(java_string_t)>("getSystemService")(context, java_string_t(bare_jni_env(), static_cast<const char *>(name)));

  return java_object_t<C>(service);
}

// A binding that calls the method `M` of a `C` with the signature `F`, for the
// many methods that need nothing more.
template <java_class_name_t C, java_class_name_t M, typename F>
struct bare_ndk__method_t;

template <java_class_name_t C, java_class_name_t M, typename R, typename... A>
struct bare_ndk__method_t<C, M, R(A...)> {
  static R
  call(js_env_t *, java_object_t<C> object, A... args) {
    return object.get_class().template get_method<R(A...)>(M)(object, args...);
  }

  static R
  call_static(js_env_t *, A... args) {
    return bare_ndk__type<C>().template get_static_method<R(A...)>(M)(args...);
  }
};

template <java_class_name_t C, java_class_name_t M, typename F>
static constexpr auto bare_ndk__method = &bare_ndk__method_t<C, M, F>::call;

template <java_class_name_t C, java_class_name_t M, typename F>
static constexpr auto bare_ndk__static_method = &bare_ndk__method_t<C, M, F>::call_static;

// A binding that makes a `C` with the constructor of the signature `F`.
template <java_class_name_t C, typename F>
struct bare_ndk__constructor_t;

template <java_class_name_t C, typename... A>
struct bare_ndk__constructor_t<C, void(A...)> {
  static java_object_t<C>
  call(js_env_t *, A... args) {
    return bare_ndk__type<C>()(args...);
  }
};

template <java_class_name_t C, typename F>
static constexpr auto bare_ndk__constructor = &bare_ndk__constructor_t<C, F>::call;

#define BARE_NDK_EXPORT(name, ...) \
  { \
    int err = js_set_property<__VA_ARGS__, bare_ndk__function_options>(env, exports, name); \
    assert(err == 0); \
  }

#define BARE_NDK_CONSTANT(name, value) \
  { \
    int err = js_set_property(env, exports, name, int32_t(value)); \
    assert(err == 0); \
  }
