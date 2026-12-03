import { Wrapper } from 'bare-jni-registry'
import NDKObject = require('./object')
import NDKClipData = require('./clip-data')

/** The clipboard of the system, as an `android.content.ClipboardManager`. */
interface NDKClipboardManager extends NDKObject {
  /** Put `clip` on the clipboard. */
  setPrimaryClip(clip: Wrapper): this

  /** What is on the clipboard, or `null`. */
  getPrimaryClip(): NDKClipData | null

  hasPrimaryClip(): boolean

  clearPrimaryClip(): this
}

declare class NDKClipboardManager {
  protected constructor()
}

/** The clipboard manager of the activity. It already exists, so it is not constructed. */
declare const clipboardManager: NDKClipboardManager

export = clipboardManager
