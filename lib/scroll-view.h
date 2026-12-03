#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "activity.h"
#include "bridging.h"

enum {
  bare_ndk_scroll_view_event_scroll_changed = 1 << 0,
};

static void
bare_ndk_scroll_view__on_scroll(java_env_t env, java_object_t<"to/holepunch/bare/ndk/ScrollView"> receiver, int32_t x, int32_t y, int32_t old_x, int32_t old_y) {
  bare_ndk__emit(receiver, "scrollChanged", x, y, old_x, old_y);
}

static void
bare_ndk_horizontal_scroll_view__on_scroll(java_env_t env, java_object_t<"to/holepunch/bare/ndk/HorizontalScrollView"> receiver, int32_t x, int32_t y, int32_t old_x, int32_t old_y) {
  bare_ndk__emit(receiver, "scrollChanged", x, y, old_x, old_y);
}

static void
bare_ndk_scroll_view_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/ndk/ScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/ScrollView">(jni))
    .register_natives(java_native_method_t<bare_ndk_scroll_view__on_scroll>("onScroll"));

  java_class_t<"to/holepunch/bare/ndk/HorizontalScrollView">(jni, bare_ndk__class<"to/holepunch/bare/ndk/HorizontalScrollView">(jni))
    .register_natives(java_native_method_t<bare_ndk_horizontal_scroll_view__on_scroll>("onScroll"));
}

// `ScrollView` only scrolls vertically and `HorizontalScrollView` only
// horizontally, so the axis is chosen when the view is made. Both have
// `setEvents`, which is looked up on the class of the view.
static void
bare_ndk_scroll_view_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("scrollViewInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/ScrollView">)
  BARE_NDK_EXPORT("horizontalScrollViewInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/HorizontalScrollView">)
  BARE_NDK_EXPORT("scrollViewEventMask", bare_ndk__method<"android/view/View", "setEvents", void(int32_t)>)

  BARE_NDK_CONSTANT("SCROLL_VIEW_EVENT_SCROLL_CHANGED", bare_ndk_scroll_view_event_scroll_changed)
}
