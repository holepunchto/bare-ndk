const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKWebSettings extends NDKObject {
  getJavaScriptEnabled() {
    return binding.webSettingsJavaScriptEnabled(this._tag)
  }

  setJavaScriptEnabled(javaScriptEnabled) {
    binding.webSettingsJavaScriptEnabled(this._tag, javaScriptEnabled)

    return this
  }

  getDomStorageEnabled() {
    return binding.webSettingsDomStorageEnabled(this._tag)
  }

  setDomStorageEnabled(domStorageEnabled) {
    binding.webSettingsDomStorageEnabled(this._tag, domStorageEnabled)

    return this
  }

  getUserAgentString() {
    return binding.webSettingsUserAgentString(this._tag)
  }

  setUserAgentString(userAgentString) {
    binding.webSettingsUserAgentString(this._tag, userAgentString ?? undefined)

    return this
  }
}
