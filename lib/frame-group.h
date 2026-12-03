#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

// Matches `FrameGroup`, which is where the mask is checked.
enum {
  bare_ndk_frame_group_event_size_changed = 1 << 0,
  bare_ndk_frame_group_event_insets_changed = 1 << 5,
  bare_ndk_frame_group_event_configuration_changed = 1 << 6,
  bare_ndk_frame_group_event_down = 1 << 1,
  bare_ndk_frame_group_event_move = 1 << 2,
  bare_ndk_frame_group_event_up = 1 << 3,
  bare_ndk_frame_group_event_cancel = 1 << 4,
};

// Called by Android, so it is registered on the Java class instead of exported.
// The registry finds the wrapper for the receiver.
static void
bare_ndk_frame_group__on_resize(java_env_t env, java_object_t<"to/holepunch/bare/ndk/FrameGroup"> receiver, int32_t width, int32_t height, int32_t old_width, int32_t old_height) {
  bare_ndk__emit(receiver, "sizeChanged", width, height, old_width, old_height);
}

static void
bare_ndk_frame_group__on_touch(java_env_t env, java_object_t<"to/holepunch/bare/ndk/FrameGroup"> receiver, int32_t event, float x, float y, int32_t pointer) {
  const char *name;

  switch (event) {
  case bare_ndk_frame_group_event_down:
    name = "down";
    break;
  case bare_ndk_frame_group_event_move:
    name = "move";
    break;
  case bare_ndk_frame_group_event_up:
    name = "up";
    break;
  case bare_ndk_frame_group_event_cancel:
    name = "cancel";
    break;
  default:
    return;
  }

  bare_ndk__emit(receiver, name, x, y, pointer);
}

static void
bare_ndk_frame_group__on_insets(java_env_t env, java_object_t<"to/holepunch/bare/ndk/FrameGroup"> receiver) {
  bare_ndk__emit(receiver, "insetsChanged");
}

static void
bare_ndk_frame_group__on_configuration(java_env_t env, java_object_t<"to/holepunch/bare/ndk/FrameGroup"> receiver, java_object_t<"android/content/res/Configuration"> configuration) {
  bare_ndk__emit(receiver, "configurationChanged", configuration);
}

static void
bare_ndk_frame_group_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/FrameGroup">(jni, bare_ndk__class<"to/holepunch/bare/ndk/FrameGroup">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_frame_group__on_resize>("onResize"),
      java_native_method_t<bare_ndk_frame_group__on_touch>("onTouch"),
      java_native_method_t<bare_ndk_frame_group__on_insets>("onInsets"),
      java_native_method_t<bare_ndk_frame_group__on_configuration>("onConfiguration")
    );
}

static void
bare_ndk_frame_group_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("frameGroupInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/FrameGroup">)
  BARE_NDK_EXPORT("frameGroupSetFrame", bare_ndk__method<"to/holepunch/bare/ndk/FrameGroup", "setFrame", void(java_object_t<"android/view/View">, int32_t, int32_t, int32_t, int32_t)>)
  BARE_NDK_EXPORT("frameGroupEventMask", bare_ndk__method<"to/holepunch/bare/ndk/FrameGroup", "setEvents", void(int32_t)>)

  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_SIZE_CHANGED", bare_ndk_frame_group_event_size_changed)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_INSETS_CHANGED", bare_ndk_frame_group_event_insets_changed)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_CONFIGURATION_CHANGED", bare_ndk_frame_group_event_configuration_changed)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_DOWN", bare_ndk_frame_group_event_down)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_MOVE", bare_ndk_frame_group_event_move)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_UP", bare_ndk_frame_group_event_up)
  BARE_NDK_CONSTANT("FRAME_GROUP_EVENT_CANCEL", bare_ndk_frame_group_event_cancel)
}
