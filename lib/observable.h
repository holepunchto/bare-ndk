#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

// An object that Android made, rather than one of the classes of this module,
// has no way to report events.
static bool
bare_ndk_observable_is_instance(js_env_t *env, java_object_t<"java/lang/Object"> object) {
  JNIEnv *jni = bare_jni_env();

  return jni->IsInstanceOf(object, bare_ndk__class<"to/holepunch/bare/ndk/Observable">(jni));
}

static void
bare_ndk_observable_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("observableIsInstance", bare_ndk_observable_is_instance)
  BARE_NDK_EXPORT("observableSetEvents", bare_ndk__method<"to/holepunch/bare/ndk/Observable", "setEvents", void(int32_t)>)
}
