import { Wrapper } from 'bare-jni-registry'
import NDKView = require('./view')
import NDKTypeface = require('./typeface')

/** A view that shows text, as an `android.widget.TextView`. */
interface NDKTextView<M extends Record<keyof M, unknown[]> = {}> extends NDKView<M> {
  /** The text, without its styling. */
  getText(): string

  /**
   * Show `text`, a string or an `NDKSpannableStringBuilder`, or nothing when `null`. A view
   * that has been measured must have a parent before its text changes, as Android reads the
   * layout parameters that the parent gives it.
   */
  setText(text: string | Wrapper | null): this

  /** The height of each line. */
  getLineHeight(): number

  setLineHeight(lineHeight: number): this

  /** The `add` given to `setLineSpacing()`. */
  getLineSpacingExtra(): number

  /** The `multiplier` given to `setLineSpacing()`. */
  getLineSpacingMultiplier(): number

  /** Space each line by its natural height times `multiplier`, plus `add`. */
  setLineSpacing(add: number, multiplier: number): this

  /** The size of the text, in pixels. */
  getTextSize(): number

  /** Set the size of the text in scaled pixels, which follow the font size the user chose. */
  setTextSize(size: number): this

  /** Set the size of the text in `unit`, a `TypedValue.COMPLEX_UNIT_*` constant. */
  setTextSize(unit: number, size: number): this

  getCurrentTextColor(): number

  setTextColor(textColor: number): this

  getTypeface(): NDKTypeface | null
  /** Use `typeface`, or the default typeface when `null`. */
  setTypeface(typeface: Wrapper | null): this

  /** Where the text sits in the view, as `Gravity` flags combined with `|`. */
  getGravity(): number

  setGravity(gravity: number): this

  /** Whether lines are stretched to fill the width, as a `Layout.JUSTIFICATION_MODE_*` constant. */
  getJustificationMode(): number

  setJustificationMode(justificationMode: number): this

  getMaxLines(): number

  setMaxLines(maxLines: number): this

  /** The number of lines of the last layout, or 0 before the view has been measured. */
  getLineCount(): number

  /** Where text that does not fit is cut off, as a `TextUtils.TruncateAt` constant, or `null` for nowhere. */
  getEllipsize(): string | null

  setEllipsize(ellipsize: string | null): this
}

declare class NDKTextView<M extends Record<keyof M, unknown[]> = {}> {
  constructor()
}

export = NDKTextView
