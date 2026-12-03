import NDKObject = require('./object')

/** The settings of a web view, as an `android.webkit.WebSettings`. */
interface NDKWebSettings extends NDKObject {
  getJavaScriptEnabled(): boolean

  setJavaScriptEnabled(javaScriptEnabled: boolean): this

  getDomStorageEnabled(): boolean

  setDomStorageEnabled(domStorageEnabled: boolean): this

  getUserAgentString(): string

  setUserAgentString(userAgentString: string): this
}

declare class NDKWebSettings {
  protected constructor()
}

export = NDKWebSettings
