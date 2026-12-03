#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_edit_text_event_text_changed = 1 << 0,
  bare_ndk_edit_text_event_selection_changed = 1 << 1,
  bare_ndk_edit_text_event_focus_changed = 1 << 2,
  bare_ndk_edit_text_event_editor_action = 1 << 3,
};

static void
bare_ndk_edit_text__on_selection(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, int32_t start, int32_t end) {
  bare_ndk__emit(receiver, "selectionChanged", start, end);
}

static void
bare_ndk_edit_text__on_focus(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, bool focused, int32_t direction, java_object_t<"android/graphics/Rect"> previous) {
  bare_ndk__emit(receiver, "focusChanged", focused, direction, previous);
}

static void
bare_ndk_edit_text__on_action(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, int32_t action) {
  bare_ndk__emit(receiver, "editorAction", action);
}

static void
bare_ndk_edit_text__on_text(java_env_t env, java_object_t<"to/holepunch/bare/ndk/EditText"> receiver, std::string text, int32_t start, int32_t length_before, int32_t length_after) {
  bare_ndk__emit(receiver, "textChanged", text, start, length_before, length_after);
}

static void
bare_ndk_edit_text_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/EditText">(jni, bare_ndk__class<"to/holepunch/bare/ndk/EditText">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_edit_text__on_text>("onText"),
      java_native_method_t<bare_ndk_edit_text__on_selection>("onSelection"),
      java_native_method_t<bare_ndk_edit_text__on_focus>("onFocus"),
      java_native_method_t<bare_ndk_edit_text__on_action>("onAction")
    );
}

static void
bare_ndk_edit_text_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("editTextInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/EditText">)
  BARE_NDK_EXPORT("editTextEventMask", bare_ndk__method<"to/holepunch/bare/ndk/EditText", "setEvents", void(int32_t)>)
  BARE_NDK_EXPORT("editTextSetSelection", bare_ndk__method<"android/widget/EditText", "setSelection", void(int32_t)>)
  BARE_NDK_EXPORT("editTextSetSelectionRange", bare_ndk__method<"android/widget/EditText", "setSelection", void(int32_t, int32_t)>)

  BARE_NDK_CONSTANT("EDIT_TEXT_EVENT_TEXT_CHANGED", bare_ndk_edit_text_event_text_changed)
  BARE_NDK_CONSTANT("EDIT_TEXT_EVENT_SELECTION_CHANGED", bare_ndk_edit_text_event_selection_changed)
  BARE_NDK_CONSTANT("EDIT_TEXT_EVENT_FOCUS_CHANGED", bare_ndk_edit_text_event_focus_changed)
  BARE_NDK_CONSTANT("EDIT_TEXT_EVENT_EDITOR_ACTION", bare_ndk_edit_text_event_editor_action)
}
