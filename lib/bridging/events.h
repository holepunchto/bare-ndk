#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "objects.h"
#include "state.h"

// Emits `event` with `args` on the wrapper of `object`, if it has one. Java
// objects arrive as tags, which the wrapper turns into objects before emitting.
template <typename... A>
static void
bare_ndk__emit(jobject object, const char *event, A... args) {
  int err;

  bare_ndk_state_t *state = bare_ndk__state(object);

  if (state == nullptr) return;

  js_env_t *env = state->env;

  js_scope_t scope(env);

  js_value_t *wrapper = bare_jni_lookup(env, state->registry, object);

  if (wrapper) {
    js_function_t<void, js_receiver_t, const char *, A...> dispatch;
    err = js_get_property(env, wrapper, "_dispatch", dispatch);
    assert(err == 0);

    err = js_call_function(env, dispatch, js_receiver_t(wrapper), event, args...);
    assert(err == 0 || err == js_pending_exception || err == js_uncaught_exception);
  }
}
