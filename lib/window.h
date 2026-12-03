#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include <string>
#include <variant>

#include "bridging.h"

static void
bare_ndk_window_set_background_drawable_resource(js_env_t *env, java_object_t<"android/view/Window"> window, std::variant<std::string, int32_t> resource) {
  window.get_class().get_method<void(int32_t)>("setBackgroundDrawableResource")(window, bare_ndk__resource<"android/R$drawable">(resource));
}

static void
bare_ndk_window_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("windowSetBackgroundDrawableResource", bare_ndk_window_set_background_drawable_resource)
}
