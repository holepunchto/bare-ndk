#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "objects.h"
#include "state.h"

// Emits `event` with `args` on the wrapper of `object`, if it has one.
template <typename... A>
static void
bare_ndk__emit(jobject object, const char *event, A... args) {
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

    err = js_call_function(env, js_function_t<void, js_receiver_t, const char *, A...>(emit), js_receiver_t(wrapper), event, args...);
    assert(err == 0 || err == js_pending_exception);
  }

  err = js_close_handle_scope(env, scope);
  assert(err == 0);
}
