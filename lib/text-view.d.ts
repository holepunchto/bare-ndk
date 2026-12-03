import { Wrapper } from 'bare-jni-registry'
import NDKSpannableStringBuilder = require('./spannable-string-builder')
import NDKSpannedString = require('./spanned-string')
import NDKView = require('./view')
import NDKTypeface = require('./typeface')

/** A view that shows text, as an `android.widget.TextView`. */
interface NDKTextView<M extends Record<keyof M, unknown[]> = {}> extends NDKView<M> {
  /**
   * The text: a string for plain text, or an `NDKSpannedString` for styled text. Styled text of
   * another kind is returned as a string, without its styling.
   */
  getText(): string | NDKSpannedString | NDKSpannableStringBuilder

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

  /** Text shown while the field is empty. */
  getHint(): string | null
  setHint(hint: string | null): this

  getCurrentHintTextColor(): number

  setHintTextColor(hintTextColor: number): this

  /**
   * The kind of text, as one `InputType.TYPE_CLASS_*` combined with flags and a variation.
   * Compare `getInputType() & InputType.TYPE_MASK_CLASS` against a class, because the classes share
   * bits.
   */
  getInputType(): number

  setInputType(inputType: number): this

  /** What the return key of the soft keyboard does, as an `EditorInfo.IME_ACTION_*` constant. */
  getImeOptions(): number

  setImeOptions(imeOptions: number): this

  /** Where the selection starts. With nothing selected, it is the caret. */
  getSelectionStart(): number

  /** Where the selection ends. With nothing selected, it is the caret. */
  getSelectionEnd(): number
}

declare class NDKTextView<M extends Record<keyof M, unknown[]> = {}> {
  constructor()
}

export = NDKTextView
