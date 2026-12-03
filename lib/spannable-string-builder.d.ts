import { Wrapper } from 'bare-jni-registry'
import NDKObject = require('./object')

/** Builds styled text out of spans, as an `android.text.SpannableStringBuilder`. */
interface NDKSpannableStringBuilder extends NDKObject {
  length(): number

  /** The text, without its styling. */
  toString(): string

  /** Add a string or another builder at the end. */
  append(text: string | Wrapper): this

  /**
   * Style the text from `start` to `end` with `span`. `flags` is a `Spanned.SPAN_*`
   * constant and decides whether text typed at either end is styled too.
   */
  setSpan(span: Wrapper, start: number, end: number, flags: number): this
}

declare class NDKSpannableStringBuilder {
  constructor()
}

export = NDKSpannableStringBuilder
