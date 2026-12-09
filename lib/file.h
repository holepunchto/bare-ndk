#pragma once

#include <assert.h>
#include <jnitl/std.h>
#include <js.h>
#include <jstl/std.h>

#include "bridging.h"

static void
bare_ndk_file_exports(js_env_t *env, js_object_t exports) {
  BARE_NDK_EXPORT("fileGetAbsolutePath", bare_ndk__method<"java/io/File", "getAbsolutePath", std::string()>)
}
