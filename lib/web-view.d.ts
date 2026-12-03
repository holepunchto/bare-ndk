import NDKView = require('./view')
import NDKWebSettings = require('./web-settings')

/** A view that shows web content, as an `android.webkit.WebView`. */
interface NDKWebView extends NDKView {
  getSettings(): NDKWebSettings

  loadUrl(url: string): this

  /**
   * Load `data` as the page. A `null` `mimeType` means `text/html`. An `encoding` of `base64`
   * means `data` is in Base64, and any other means it is percent-encoded.
   */
  loadData(data: string, mimeType: string | null, encoding: string | null): this

  /**
   * Load `data` as the page, with relative links resolving against `baseURL`, or `about:blank`
   * when `null`. `historyURL` is what going back returns to.
   */
  loadDataWithBaseURL(
    baseURL: string | null,
    data: string,
    mimeType: string | null,
    encoding: string | null,
    historyURL: string | null
  ): this
}

declare class NDKWebView {
  constructor()

  /** Let Chrome's DevTools inspect every web view in the app. */
  static setWebContentsDebuggingEnabled(enabled: boolean): typeof NDKWebView
}

export = NDKWebView
