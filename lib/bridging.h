#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl.h>
#include <jstl/std.h>
#include <optional>
#include <stdint.h>
#include <string>
#include <utf.h>

#include "registry.h"

// What the addon keeps between calls. It belongs to one instantiation, because
// an addon can be loaded more than once in a process. Bindings reach it through
// their data pointer.
typedef struct bare_ndk_state_s bare_ndk_state_t;

struct bare_ndk_state_s {
  bare_jni_registry_t *registry;
  js_env_t *env;

  bare_ndk_state_t *next;
};

// A callback from Java carries no hint of which instantiation it belongs to,
// because JNI binds native methods to a class. The live states are kept in a
// list, and the callback belongs to the one that has a wrapper for the
// receiver.
static bare_ndk_state_t *bare_ndk__states = nullptr;

static bare_ndk_state_t *
bare_ndk__state(jobject object) {
  for (bare_ndk_state_t *state = bare_ndk__states; state; state = state->next) {
    if (bare_jni_find(state->registry, bare_jni_env(), object)) return state;
  }

  return nullptr;
}

static void
bare_ndk__on_state_release(js_env_t *env, void *data, void *finalize_hint) {
  auto state = static_cast<bare_ndk_state_t *>(data);

  for (bare_ndk_state_t **link = &bare_ndk__states; *link; link = &(*link)->next) {
    if (*link != state) continue;

    *link = state->next;
    break;
  }

  bare_jni_registry_release(state->registry);

  delete state;
}

static bare_ndk_state_t *
bare_ndk_state_create(js_env_t *env, js_value_t *exports) {
  int err;

  auto state = new bare_ndk_state_t();

  state->registry = bare_jni_registry_create(env, exports);
  state->env = env;

  state->next = bare_ndk__states;
  bare_ndk__states = state;

  err = js_add_finalizer(env, exports, state, bare_ndk__on_state_release, nullptr, nullptr);
  assert(err == 0);

  return state;
}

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
static int
bare_ndk__read_object(js_env_t *env, bare_ndk_state_t *state, js_value_t *value, const char *name, java_object_t<N> *result) {
  int err;

  JNIEnv *jni = bare_jni_env();

  jobject object;
  err = bare_jni_read_type(env, state->registry, value, name, bare_ndk__class<N>(jni), &object);
  if (err < 0) return err;

  *result = java_object_t<N>(jni, object);

  return 0;
}

// Bindings take `undefined` where Java takes `null`, so an optional value reads
// as `std::nullopt` from `undefined`.
template <typename T>
static int
bare_ndk__read_value(js_env_t *env, js_value_t *value, T &result) {
  return js_type_info_t<T>::template unmarshall<js_type_options_t{}>(env, value, result);
}

// Looks up a static field by a name that the caller gave. Java reports a name it
// does not have with an error that would end the process, so it is thrown as a
// `TypeError` instead.
template <typename T, java_class_name_t N>
static int
bare_ndk__static_field(js_env_t *env, const std::string &name, T *result) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<N>(jni, bare_ndk__class<N>(jni));

  try {
    *result = type.template get_static_field<T>(name).get();
  } catch (const java_exception_t &) {
    int err = js_throw_type_errorf(env, nullptr, "%s has no field named '%s'", static_cast<const char *>(N), name.c_str());
    assert(err == 0);

    return -1;
  }

  return 0;
}

// Reads a resource, given either by its field name in `R` or by an id that
// Android returned.
template <java_class_name_t N>
static int
bare_ndk__read_resource(js_env_t *env, js_value_t *value, int32_t *result) {
  int err;

  bool is_name;
  err = js_is_string(env, value, &is_name);
  assert(err == 0);

  if (!is_name) {
    err = js_get_value(env, js_number_t(value), *result);
    assert(err == 0);

    return 0;
  }

  std::string name;
  err = js_get_value(env, js_string_t(value), name);
  assert(err == 0);

  return bare_ndk__static_field<int32_t, N>(env, name, result);
}

static int
bare_ndk__read_optional_string(js_env_t *env, js_value_t *value, java_object_t<"java/lang/String"> *result) {
  int err;

  std::optional<std::string> string;
  err = bare_ndk__read_value(env, value, string);
  if (err < 0) return err;

  JNIEnv *jni = bare_jni_env();

  *result = string ? java_object_t<"java/lang/String">(jni, java_string_t(jni, *string)) : java_object_t<"java/lang/String">();

  return 0;
}

template <java_class_name_t N>
static int
bare_ndk__read_optional_object(js_env_t *env, bare_ndk_state_t *state, js_value_t *value, const char *name, java_object_t<N> *result) {
  int err;

  std::optional<js_handle_t> handle;
  err = bare_ndk__read_value(env, value, handle);
  if (err < 0) return err;

  if (!handle) {
    *result = java_object_t<N>();

    return 0;
  }

  return bare_ndk__read_object(env, state, static_cast<js_value_t *>(*handle), name, result);
}

template <java_class_name_t N>
static js_value_t *
bare_ndk__tag(js_env_t *env, bare_ndk_state_t *state, const java_object_t<N> &object) {
  int err;

  js_value_t *result;
  err = js_create_uint32(env, bare_jni_tag(state->registry, object), &result);
  assert(err == 0);

  return result;
}

template <java_class_name_t N>
static js_value_t *
bare_ndk__tag_or_null(js_env_t *env, bare_ndk_state_t *state, const java_object_t<N> &object) {
  int err;

  if (static_cast<jobject>(object) != nullptr) return bare_ndk__tag(env, state, object);

  js_value_t *result;
  err = js_get_null(env, &result);
  assert(err == 0);

  return result;
}

// A property of a `C` that holds a `T` or `null`, read with `getter` and written
// with `setter`.
template <java_class_name_t C, java_class_name_t T>
static js_value_t *
bare_ndk__object_property(js_env_t *env, js_callback_info_t *info, const char *getter, const char *setter) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_ndk_state_t *state;
  err = js_get_callback_info(env, info, &argc, argv, nullptr, (void **) &state);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  java_object_t<C> object;
  err = bare_ndk__read_object(env, state, argv[0], "object", &object);
  if (err < 0) return nullptr;

  if (argc == 1) {
    auto value = object.get_class().template get_method<java_object_t<T>()>(getter)(object);

    return bare_ndk__tag_or_null(env, state, value);
  }

  java_object_t<T> value;
  err = bare_ndk__read_optional_object(env, state, argv[1], "value", &value);
  if (err < 0) return nullptr;

  object.get_class().template get_method<void(java_object_t<T>)>(setter)(object, value);

  return nullptr;
}

// Emit `event` with the arguments that `build` writes to `argv`, inside the
// handle scope of the call. `build` returns how many it wrote.
template <typename F>
static void
bare_ndk__emit_with(jobject object, const char *event, F build) {
  int err;

  bare_ndk_state_t *state = bare_ndk__state(object);

  if (state == nullptr) return;

  js_env_t *env = state->env;

  js_handle_scope_t *scope;
  err = js_open_handle_scope(env, &scope);
  assert(err == 0);

  js_value_t *wrapper = bare_jni_lookup(env, state->registry, object);

  if (wrapper) {
    js_value_t *emit;
    err = js_get_named_property(env, wrapper, "emit", &emit);
    assert(err == 0);

    js_value_t *argv[8];

    err = js_create_string_utf8(env, reinterpret_cast<const utf8_t *>(event), (size_t) -1, &argv[0]);
    assert(err == 0);

    size_t argc = build(env, &argv[1]);

    assert(argc + 1 <= 8);

    err = js_call_function(env, wrapper, emit, argc + 1, argv, nullptr);
    assert(err == 0 || err == js_pending_exception);
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}

static void
bare_ndk__emit(jobject object, const char *event, size_t argc, const double args[]) {
  bare_ndk__emit_with(object, event, [&](js_env_t *env, js_value_t **argv) {
    for (size_t i = 0; i < argc; i++) {
      int err = js_create_double(env, args[i], &argv[i]);
      assert(err == 0);
    }

    return argc;
  });
}

// Emit `event` with `text` followed by `args`.
static void
bare_ndk__emit_text(jobject object, const char *event, const std::string &text, size_t argc, const int32_t args[]) {
  bare_ndk__emit_with(object, event, [&](js_env_t *env, js_value_t **argv) {
    int err = js_create_string_utf8(env, reinterpret_cast<const utf8_t *>(text.c_str()), text.size(), &argv[0]);
    assert(err == 0);

    for (size_t i = 0; i < argc; i++) {
      err = js_create_int32(env, args[i], &argv[i + 1]);
      assert(err == 0);
    }

    return argc + 1;
  });
}

// A `Rect` as a plain object with the same fields, or `null`.
static js_value_t *
bare_ndk__rect(js_env_t *env, java_object_t<"android/graphics/Rect"> rect) {
  int err;

  js_value_t *result;

  if (static_cast<jobject>(rect) == nullptr) {
    err = js_get_null(env, &result);
    assert(err == 0);

    return result;
  }

  err = js_create_object(env, &result);
  assert(err == 0);

  auto type = rect.get_class();

  for (auto name : {"left", "top", "right", "bottom"}) {
    js_value_t *value;
    err = js_create_int32(env, rect.get(type.get_field<int32_t>(name)), &value);
    assert(err == 0);

    err = js_set_named_property(env, result, name, value);
    assert(err == 0);
  }

  return result;
}

// A `Configuration` as a plain object with the fields the module reads.
static js_value_t *
bare_ndk__configuration(js_env_t *env, java_object_t<"android/content/res/Configuration"> configuration) {
  int err;

  auto type = configuration.get_class();

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  for (auto name : {"uiMode", "orientation", "densityDpi", "screenWidthDp", "screenHeightDp", "smallestScreenWidthDp"}) {
    js_value_t *value;
    err = js_create_int32(env, configuration.get(type.get_field<int32_t>(name)), &value);
    assert(err == 0);

    err = js_set_named_property(env, result, name, value);
    assert(err == 0);
  }

  js_value_t *scale;
  err = js_create_double(env, configuration.get(type.get_field<float>("fontScale")), &scale);
  assert(err == 0);

  err = js_set_named_property(env, result, "fontScale", scale);
  assert(err == 0);

  return result;
}
