#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "registry.h"

// What the addon keeps between calls. It belongs to one instantiation, because
// an addon can be loaded more than once in a process, each time in its own
// environment.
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

// Marshalling a Java object needs the registry, but a type has no data pointer,
// so it finds the state by the environment it is marshalled in.
static bare_ndk_state_t *
bare_ndk__state(js_env_t *env) {
  for (bare_ndk_state_t *state = bare_ndk__states; state; state = state->next) {
    if (state->env == env) return state;
  }

  assert(false);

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
