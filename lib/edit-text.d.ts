import NDKTextView = require('./text-view')

/** A view for editing text, as an `android.widget.EditText`. */
interface NDKEditText extends NDKTextView<NDKEditText.Events> {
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

  /** Select from `start` to `stop`, or put the caret at `start`. */
  setSelection(start: number, stop?: number): this

  /**
   * Take the focus, which shows the soft keyboard once the window has the focus itself. Until
   * then, show it with `getWindowInsetsController().show(NDKWindowInsets.Type.ime())`. `true` if the
   * field took the focus.
   */
  requestFocus(): boolean

  /** Give up the focus and hide the soft keyboard. */
  clearFocus(): this
}

declare class NDKEditText {
  constructor()
}

declare namespace NDKEditText {
  export interface Events {
    /** `lengthBefore` characters at `start` were replaced by `lengthAfter` new ones in `text`. */
    textChanged: [text: string, start: number, lengthBefore: number, lengthAfter: number]

    selectionChanged: [start: number, end: number]

    /**
     * The field got or lost the focus. `focused` is 1 or 0, `direction` is a `View.FOCUS_*`
     * constant or 0, and `previous` is where the focus was before, or `null`.
     */
    focusChanged: [
      focused: number,
      direction: number,
      previous: { left: number; top: number; right: number; bottom: number } | null
    ]

    /** The user pressed the action key of the soft keyboard, as an `EditorInfo.IME_ACTION_*`. */
    editorAction: [action: number]
  }
}

export = NDKEditText
