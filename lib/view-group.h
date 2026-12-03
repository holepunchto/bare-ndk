#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_view_group_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("viewGroupAddView", bare_ndk__method<"android/view/ViewGroup", "addView", void(java_object_t<"android/view/View">, int32_t)>)
  BARE_NDK_EXPORT("viewGroupRemoveView", bare_ndk__method<"android/view/ViewGroup", "removeView", void(java_object_t<"android/view/View">)>)
  BARE_NDK_EXPORT("viewGroupGetClipChildren", bare_ndk__method<"android/view/ViewGroup", "getClipChildren", bool()>)
  BARE_NDK_EXPORT("viewGroupSetClipChildren", bare_ndk__method<"android/view/ViewGroup", "setClipChildren", void(bool)>)
}
