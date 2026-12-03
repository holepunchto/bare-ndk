import NDKObject = require('./object')

/** A dialog with a title, a message and up to three buttons, as an `android.app.AlertDialog`. */
interface NDKAlertDialog extends NDKObject<NDKAlertDialog.Events> {
  show(): this

  cancel(): this

  /** Close the dialog without cancelling it, so it does not emit `cancel`. */
  dismiss(): this
}

declare class NDKAlertDialog {
  protected constructor()

  static readonly Builder: typeof NDKAlertDialogBuilder
}

/** Makes an `NDKAlertDialog`, as an `android.app.AlertDialog.Builder`. */
interface NDKAlertDialogBuilder extends NDKObject {
  setTitle(title: string | null): this

  setMessage(message: string | null): this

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
    /** A button was pressed. `which` is a `DialogInterface.BUTTON_*` constant. */
    click: [which: number]

    /** The dialog was cancelled, such as with the back gesture or `cancel()`. */
    cancel: []
  }
}

export = NDKAlertDialog
