const binding = require('../binding')
const wrap = require('./wrap')
const NDKView = require('./view')
const NDKWebSettings = require('./web-settings')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKWebView extends NDKView {
  _init() {
    return binding.webViewInit()
  }

  static setWebContentsDebuggingEnabled(enabled) {
    binding.webViewSetWebContentsDebuggingEnabled(enabled)
    return this
  }

  getSettings() {
    return wrap(NDKWebSettings, binding.webViewSettings(this._tag))
  }

  loadUrl(url) {
    validateNoNullBytes(url, 'url')

    binding.webViewLoadUrl(this._tag, url)
    return this
  }

  loadData(data, mimeType, encoding) {
    validateNoNullBytes(data, 'data')

    binding.webViewLoadData(this._tag, data, mimeType ?? undefined, encoding ?? undefined)
    return this
  }

  loadDataWithBaseURL(baseURL, data, mimeType, encoding, historyURL) {
    validateNoNullBytes(baseURL, 'baseURL')
    validateNoNullBytes(data, 'data')
    validateNoNullBytes(historyURL, 'historyURL')

    binding.webViewLoadDataWithBaseURL(
      this._tag,
      baseURL ?? undefined,
      data,
      mimeType ?? undefined,
      encoding ?? undefined,
      historyURL ?? undefined
    )
    return this
  }
}
