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

  get settings() {
    return wrap(NDKWebSettings, binding.webViewSettings(this._tag))
  }

  loadUrl(url) {
    validateNoNullBytes(url, 'url')

    binding.webViewLoadUrl(this._tag, url)
    return this
  }

  loadData(data, mimeType = 'text/html', encoding = 'utf-8') {
    validateNoNullBytes(data, 'data')

    binding.webViewLoadData(this._tag, data, mimeType, encoding)
    return this
  }

  loadDataWithBaseURL(
    baseURL,
    data,
    mimeType = 'text/html',
    encoding = 'utf-8',
    historyURL = baseURL
  ) {
    validateNoNullBytes(baseURL, 'baseURL')
    validateNoNullBytes(data, 'data')
    validateNoNullBytes(historyURL, 'historyURL')

    binding.webViewLoadDataWithBaseURL(this._tag, baseURL, data, mimeType, encoding, historyURL)
    return this
  }
}
