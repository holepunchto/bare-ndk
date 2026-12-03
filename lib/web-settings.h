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
bare_ndk_web_settings_exports(js_env_t *env, js_value_t *exports) {
  BARE_NDK_EXPORT("webSettingsGetJavaScriptEnabled", bare_ndk__method<"android/webkit/WebSettings", "getJavaScriptEnabled", bool()>)
  BARE_NDK_EXPORT("webSettingsSetJavaScriptEnabled", bare_ndk__method<"android/webkit/WebSettings", "setJavaScriptEnabled", void(bool)>)
  BARE_NDK_EXPORT("webSettingsGetDomStorageEnabled", bare_ndk__method<"android/webkit/WebSettings", "getDomStorageEnabled", bool()>)
  BARE_NDK_EXPORT("webSettingsSetDomStorageEnabled", bare_ndk__method<"android/webkit/WebSettings", "setDomStorageEnabled", void(bool)>)
  BARE_NDK_EXPORT("webSettingsGetUserAgentString", bare_ndk__method<"android/webkit/WebSettings", "getUserAgentString", std::string()>)
  BARE_NDK_EXPORT("webSettingsSetUserAgentString", bare_ndk__method<"android/webkit/WebSettings", "setUserAgentString", void(std::optional<std::string>)>)
}
