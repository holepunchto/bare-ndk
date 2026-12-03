import NDKObject = require('./object')

/** The window of the activity, as an `android.view.Window`. */
interface NDKWindow extends NDKObject {
  /**
   * Draw a drawable behind the content of the window. `resource` is its name in
   * `android.R.drawable`, such as `'screen_background_dark'`, or a resource id from Android, such
   * as the `resourceId` of `theme.resolveAttribute('windowBackground')`.
   */
  setBackgroundDrawableResource(resource: string | number): this
}

declare class NDKWindow {
  protected constructor()
}

export = NDKWindow
