import NDKSpannableStringBuilder = require('./spannable-string-builder')
import NDKTextView = require('./text-view')

/** A view for editing text, as an `android.widget.EditText`. */
interface NDKEditText extends NDKTextView<NDKEditText.Events> {
  /** The text being edited, which changes as the user types. */
  getText(): NDKSpannableStringBuilder

  /** Select from `start` to `stop`, or put the caret at `start`. */
  setSelection(start: number, stop?: number): this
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
