import NDKTextView = require('./text-view')

/** A view for editing text, as an `android.widget.EditText`. */
interface NDKEditText extends NDKTextView<NDKEditText.Events> {
  /** Text shown while the field is empty. */
  get hint(): string | null
  set hint(value: string)

  hintTextColor: number

  /**
   * The kind of text, as one `INPUT_TYPE.CLASS_*` combined with flags and a variation. Compare
   * `inputType & INPUT_TYPE.MASK_CLASS` against a class, because the classes share bits.
   */
  inputType: number

  /** What the return key of the soft keyboard does, as an `IME_OPTIONS` constant. */
  imeOptions: number

  /** Where the selection starts. With nothing selected, it is the caret. */
  readonly selectionStart: number

  /** Where the selection ends. With nothing selected, it is the caret. */
  readonly selectionEnd: number

  /** Select from `start` to `stop`, or put the caret at `start`. */
  setSelection(start: number, stop?: number): this

  /**
   * Take the focus, which shows the soft keyboard once the window has the focus itself. Until
   * then, show it with `windowInsetsController.show(NDKWindowInsets.TYPE.IME)`.
   */
  requestFocus(): this

  /** Give up the focus and hide the soft keyboard. */
  clearFocus(): this
}

declare class NDKEditText {
  constructor()

  static readonly INPUT_TYPE: {
    readonly MASK_CLASS: number
    readonly CLASS_TEXT: number
    readonly CLASS_NUMBER: number
    readonly CLASS_PHONE: number
    readonly NUMBER_FLAG_DECIMAL: number
    readonly TEXT_FLAG_CAP_SENTENCES: number
    readonly TEXT_FLAG_CAP_WORDS: number
    readonly TEXT_FLAG_CAP_CHARACTERS: number
    readonly TEXT_FLAG_NO_SUGGESTIONS: number
    readonly TEXT_FLAG_MULTI_LINE: number
    readonly TEXT_VARIATION_PASSWORD: number
    readonly TEXT_VARIATION_EMAIL_ADDRESS: number
    readonly TEXT_VARIATION_URI: number
  }

  static readonly IME_OPTIONS: {
    readonly ACTION_UNSPECIFIED: number
    readonly ACTION_DONE: number
    readonly ACTION_GO: number
    readonly ACTION_NEXT: number
    readonly ACTION_SEARCH: number
    readonly ACTION_SEND: number
  }
}

declare namespace NDKEditText {
  export interface Events {
    /** `lengthBefore` characters at `start` were replaced by `lengthAfter` new ones in `text`. */
    textChanged: [text: string, start: number, lengthBefore: number, lengthAfter: number]

    selectionChanged: [start: number, end: number]

    /** The field got or lost the focus. `focused` is 1 or 0. */
    focusChanged: [focused: number]

    /** The user pressed the action key of the soft keyboard, as an `IME_OPTIONS.ACTION_*`. */
    editorAction: [action: number]
  }
}

export = NDKEditText
