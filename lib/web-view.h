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
bare_ndk_web_view_exports(js_env_t *env, js_object_t exports) {
  using string_t = std::optional<std::string>;

  BARE_NDK_EXPORT("webViewInit", bare_ndk__new_with_context<"to/holepunch/bare/ndk/WebView">)
  BARE_NDK_EXPORT("webViewSetWebContentsDebuggingEnabled", bare_ndk__static_method<"android/webkit/WebView", "setWebContentsDebuggingEnabled", void(bool)>)
  BARE_NDK_EXPORT("webViewGetSettings", bare_ndk__method<"android/webkit/WebView", "getSettings", java_object_t<"android/webkit/WebSettings">()>)
  BARE_NDK_EXPORT("webViewLoadUrl", bare_ndk__method<"android/webkit/WebView", "loadUrl", void(std::string)>)
  BARE_NDK_EXPORT("webViewLoadData", bare_ndk__method<"android/webkit/WebView", "loadData", void(std::string, string_t, string_t)>)
  BARE_NDK_EXPORT("webViewLoadDataWithBaseURL", bare_ndk__method<"android/webkit/WebView", "loadDataWithBaseURL", void(string_t, std::string, string_t, string_t, string_t)>)
}
