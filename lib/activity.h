#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>
#include <variant>

#include "bridging.h"

// Matches `Activity`, which is where the mask is checked.
enum {
  bare_ndk_activity_event_configuration_changed = 1 << 0,
};

static void
bare_ndk_activity__on_configuration(java_env_t env, java_object_t<"to/holepunch/bare/Activity"> receiver, java_object_t<"android/content/res/Configuration"> configuration) {
  bare_ndk__emit(receiver, "configurationChanged", configuration);
}

static void
bare_ndk_activity_register(JNIEnv *jni) {
  java_class_t<"to/holepunch/bare/Activity">(jni, bare_ndk__class<"to/holepunch/bare/Activity">(jni))
    .register_natives(
      java_native_method_t<bare_ndk_activity__on_configuration>("onConfiguration")
    );
}

static java_object_t<"android/app/Activity">
bare_ndk_activity_init(js_env_t *env) {
  return java_object_t<"android/app/Activity">(bare_ndk__context());
}

static void
bare_ndk_activity_set_theme(js_env_t *env, java_object_t<"android/app/Activity"> activity, std::variant<std::string, int32_t> style) {
  activity.get_class().get_method<void(int32_t)>("setTheme")(activity, bare_ndk__resource<"android/R$style">(style));
}

static void
bare_ndk_activity_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("activityInit", bare_ndk_activity_init)
  BARE_NDK_EXPORT("activityEventMask", bare_ndk__method<"to/holepunch/bare/Activity", "setEvents", void(int32_t)>)
  BARE_NDK_EXPORT("activitySetContentView", bare_ndk__method<"android/app/Activity", "setContentView", void(java_object_t<"android/view/View">)>)
  BARE_NDK_EXPORT("activityGetResources", bare_ndk__method<"android/app/Activity", "getResources", java_object_t<"android/content/res/Resources">()>)
  BARE_NDK_EXPORT("activityGetTheme", bare_ndk__method<"android/app/Activity", "getTheme", java_object_t<"android/content/res/Resources$Theme">()>)
  BARE_NDK_EXPORT("activitySetTheme", bare_ndk_activity_set_theme)
  BARE_NDK_EXPORT("activityGetWindow", bare_ndk__method<"android/app/Activity", "getWindow", java_object_t<"android/view/Window">()>)

  BARE_NDK_CONSTANT("ACTIVITY_EVENT_CONFIGURATION_CHANGED", bare_ndk_activity_event_configuration_changed)
}
