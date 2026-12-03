#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

// Each looper thread has a choreographer of its own, and this is the one of the
// thread the engine runs on.
static void
bare_ndk_choreographer_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("choreographerGetInstance", bare_ndk__static_method<"android/view/Choreographer", "getInstance", java_object_t<"android/view/Choreographer">()>)
  BARE_NDK_EXPORT("choreographerPostFrameCallback", bare_ndk__method<"android/view/Choreographer", "postFrameCallback", void(java_object_t<"android/view/Choreographer$FrameCallback">)>)
  BARE_NDK_EXPORT("choreographerRemoveFrameCallback", bare_ndk__method<"android/view/Choreographer", "removeFrameCallback", void(java_object_t<"android/view/Choreographer$FrameCallback">)>)
}
