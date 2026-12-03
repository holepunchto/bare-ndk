#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static int32_t
bare_ndk__motion_event_constant(const char *name) {
  JNIEnv *jni = bare_jni_env();

  auto type = java_class_t<"android/view/MotionEvent">(jni, bare_ndk__class<"android/view/MotionEvent">(jni));

  return type.get_static_field<int32_t>(name).get();
}

static void
bare_ndk_motion_event_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("motionEventObtain", bare_ndk__static_method<"android/view/MotionEvent", "obtain", java_object_t<"android/view/MotionEvent">(int64_t, int64_t, int32_t, float, float, int32_t)>)
  BARE_NDK_EXPORT("motionEventRecycle", bare_ndk__method<"android/view/MotionEvent", "recycle", void()>)
  BARE_NDK_EXPORT("motionEventGetAction", bare_ndk__method<"android/view/MotionEvent", "getAction", int32_t()>)
  BARE_NDK_EXPORT("motionEventGetX", bare_ndk__method<"android/view/MotionEvent", "getX", float()>)
  BARE_NDK_EXPORT("motionEventGetY", bare_ndk__method<"android/view/MotionEvent", "getY", float()>)
  BARE_NDK_EXPORT("motionEventGetDownTime", bare_ndk__method<"android/view/MotionEvent", "getDownTime", int64_t()>)
  BARE_NDK_EXPORT("motionEventGetEventTime", bare_ndk__method<"android/view/MotionEvent", "getEventTime", int64_t()>)

  BARE_NDK_CONSTANT("MOTION_EVENT_ACTION_DOWN", bare_ndk__motion_event_constant("ACTION_DOWN"))
  BARE_NDK_CONSTANT("MOTION_EVENT_ACTION_UP", bare_ndk__motion_event_constant("ACTION_UP"))
  BARE_NDK_CONSTANT("MOTION_EVENT_ACTION_MOVE", bare_ndk__motion_event_constant("ACTION_MOVE"))
  BARE_NDK_CONSTANT("MOTION_EVENT_ACTION_CANCEL", bare_ndk__motion_event_constant("ACTION_CANCEL"))
}
