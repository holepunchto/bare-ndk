const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKWebSettings extends NDKObject {
  getJavaScriptEnabled() {
    return binding.webSettingsGetJavaScriptEnabled(this._tag)
  }

  setJavaScriptEnabled(javaScriptEnabled) {
    binding.webSettingsSetJavaScriptEnabled(this._tag, javaScriptEnabled)

    return this
  }

  getDomStorageEnabled() {
    return binding.webSettingsGetDomStorageEnabled(this._tag)
  }

  setDomStorageEnabled(domStorageEnabled) {
    binding.webSettingsSetDomStorageEnabled(this._tag, domStorageEnabled)

    return this
  }

  getUserAgentString() {
    return binding.webSettingsGetUserAgentString(this._tag)
  }

  setUserAgentString(userAgentString) {
    binding.webSettingsSetUserAgentString(this._tag, userAgentString)

    return this
  }
}
