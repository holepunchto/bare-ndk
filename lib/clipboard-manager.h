#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <optional>
#include <string>

#include "bridging.h"

static void
bare_ndk_clipboard_manager_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("clipboardManagerInit", bare_ndk__system_service<"android/content/ClipboardManager", "clipboard">)
  BARE_NDK_EXPORT("clipboardManagerSetPrimaryClip", bare_ndk__method<"android/content/ClipboardManager", "setPrimaryClip", void(java_object_t<"android/content/ClipData">)>)
  BARE_NDK_EXPORT("clipboardManagerGetPrimaryClip", bare_ndk__method<"android/content/ClipboardManager", "getPrimaryClip", java_object_t<"android/content/ClipData">()>)
  BARE_NDK_EXPORT("clipboardManagerHasPrimaryClip", bare_ndk__method<"android/content/ClipboardManager", "hasPrimaryClip", bool()>)
  BARE_NDK_EXPORT("clipboardManagerClearPrimaryClip", bare_ndk__method<"android/content/ClipboardManager", "clearPrimaryClip", void()>)
}
