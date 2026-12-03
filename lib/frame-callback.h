#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

enum {
  bare_ndk_frame_callback_event_frame = 1 << 0,
};

static void
bare_ndk_frame_callback__on_frame(java_env_t env, java_object_t<"to/holepunch/bare/ndk/FrameCallback"> receiver, int64_t frame_time_nanos) {
  bare_ndk__emit(receiver, "frame", double(frame_time_nanos));
}

static void
bare_ndk_frame_callback_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/FrameCallback">(jni, bare_ndk__class<"to/holepunch/bare/ndk/FrameCallback">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_frame_callback__on_frame>("onFrame")
    );
}

static void
bare_ndk_frame_callback_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("frameCallbackInit", bare_ndk__constructor<"to/holepunch/bare/ndk/FrameCallback", void()>)
  BARE_NDK_EXPORT("frameCallbackEventMask", bare_ndk__method<"to/holepunch/bare/ndk/FrameCallback", "setEvents", void(int32_t)>)

  BARE_NDK_CONSTANT("FRAME_CALLBACK_EVENT_FRAME", bare_ndk_frame_callback_event_frame)
}
