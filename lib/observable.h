#pragma once

#include <assert.h>
#include <bare.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_observable_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("observableSetEvents", bare_ndk__method<"to/holepunch/bare/ndk/Observable", "setEvents", void(int32_t)>)
}
