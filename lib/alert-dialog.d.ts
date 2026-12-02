import NDKObject = require('./object')

/** A dialog with a title, a message and up to three buttons, as an `android.app.AlertDialog`. */
interface NDKAlertDialog extends NDKObject<NDKAlertDialog.Events> {
  show(): this

  cancel(): this
}

declare class NDKAlertDialog {
  protected constructor()

  static readonly BUTTON_POSITIVE: number
  static readonly BUTTON_NEGATIVE: number
  static readonly BUTTON_NEUTRAL: number

  static readonly Builder: typeof NDKAlertDialogBuilder
}

/** Makes an `NDKAlertDialog`, as an `android.app.AlertDialog.Builder`. */
interface NDKAlertDialogBuilder extends NDKObject {
  setTitle(title: string): this

  setMessage(message: string): this

  setPositiveButton(text: string): this

  setNegativeButton(text: string): this

  setNeutralButton(text: string): this

  create(): NDKAlertDialog
}

declare class NDKAlertDialogBuilder {
  constructor()
}

declare namespace NDKAlertDialog {
  export interface Events {
    /** A button was pressed. `which` is a `BUTTON_*` constant. */
    click: [which: number]

    /** The dialog was cancelled, such as with the back gesture or `cancel()`. */
    cancel: []
  }
}

export = NDKAlertDialog
