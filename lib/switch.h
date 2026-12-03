#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_switch_event_checked_changed = 1 << 0,
  bare_ndk_switch_event_focus_changed = 1 << 1,
};

static void
bare_ndk_switch__on_checked(java_env_t env, java_object_t<"to/holepunch/bare/ndk/Switch"> receiver, bool checked) {
  bare_ndk__emit(receiver, "checkedChanged", checked);
}

static void
bare_ndk_switch__on_focus(java_env_t env, java_object_t<"to/holepunch/bare/ndk/Switch"> receiver, bool focused, int32_t direction, java_object_t<"android/graphics/Rect"> previous) {
  bare_ndk__emit(receiver, "focusChanged", focused, direction, previous);
}

static void
bare_ndk_switch_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/Switch">(jni, bare_ndk__class<"to/holepunch/bare/ndk/Switch">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_switch__on_checked>("onChecked"),
      java_native_method_t<bare_ndk_switch__on_focus>("onFocus")
    );
}

static void
bare_ndk_switch_exports(js_env_t *env, js_object_t exports) {
  using drawable_t = java_object_t<"android/graphics/drawable/Drawable">;
  using color_state_list_t = java_object_t<"android/content/res/ColorStateList">;

  BARE_NDK_EXPORT("switchInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/Switch">)
  BARE_NDK_EXPORT("switchEventMask", bare_ndk__method<"to/holepunch/bare/ndk/Switch", "setEvents", void(int32_t)>)
  BARE_NDK_EXPORT("switchIsChecked", bare_ndk__method<"android/widget/CompoundButton", "isChecked", bool()>)
  BARE_NDK_EXPORT("switchSetChecked", bare_ndk__method<"android/widget/CompoundButton", "setChecked", void(bool)>)
  BARE_NDK_EXPORT("switchGetThumbDrawable", bare_ndk__method<"android/widget/Switch", "getThumbDrawable", drawable_t()>)
  BARE_NDK_EXPORT("switchSetThumbDrawable", bare_ndk__method<"android/widget/Switch", "setThumbDrawable", void(drawable_t)>)
  BARE_NDK_EXPORT("switchGetTrackDrawable", bare_ndk__method<"android/widget/Switch", "getTrackDrawable", drawable_t()>)
  BARE_NDK_EXPORT("switchSetTrackDrawable", bare_ndk__method<"android/widget/Switch", "setTrackDrawable", void(drawable_t)>)
  BARE_NDK_EXPORT("switchGetThumbTintList", bare_ndk__method<"android/widget/Switch", "getThumbTintList", color_state_list_t()>)
  BARE_NDK_EXPORT("switchSetThumbTintList", bare_ndk__method<"android/widget/Switch", "setThumbTintList", void(color_state_list_t)>)
  BARE_NDK_EXPORT("switchGetTrackTintList", bare_ndk__method<"android/widget/Switch", "getTrackTintList", color_state_list_t()>)
  BARE_NDK_EXPORT("switchSetTrackTintList", bare_ndk__method<"android/widget/Switch", "setTrackTintList", void(color_state_list_t)>)

  BARE_NDK_CONSTANT("SWITCH_EVENT_CHECKED_CHANGED", bare_ndk_switch_event_checked_changed)
  BARE_NDK_CONSTANT("SWITCH_EVENT_FOCUS_CHANGED", bare_ndk_switch_event_focus_changed)
}
