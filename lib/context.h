#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_context_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("contextGetFilesDir", bare_ndk__method<"android/content/Context", "getFilesDir", java_object_t<"java/io/File">()>)
}
