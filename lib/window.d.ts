import NDKObject = require('./object')

/** The window of the activity, as an `android.view.Window`. */
interface NDKWindow extends NDKObject {
  /** Draw the drawable with the resource id `resourceId` behind the content of the window. */
  setBackgroundDrawableResource(resourceId: number): this
}

declare class NDKWindow {
  protected constructor()
}

export = NDKWindow
