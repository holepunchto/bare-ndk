import NDKObject = require('./object')

/** Styled text that cannot change, as an `android.text.SpannedString`. */
interface NDKSpannedString extends NDKObject {
  length(): number

  /** The text, without its styling. */
  toString(): string
}

declare class NDKSpannedString {
  protected constructor()
}

export = NDKSpannedString
