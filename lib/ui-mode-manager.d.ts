import NDKObject = require('./object')

/** Light and dark mode, as an `android.app.UiModeManager`. */
interface NDKUiModeManager extends NDKObject {
  /** Choose between light and dark mode for the app, as a `MODE_NIGHT_*` constant. */
  setApplicationNightMode(mode: number): this

  readonly MODE_NIGHT_AUTO: number
  readonly MODE_NIGHT_CUSTOM: number
  readonly MODE_NIGHT_NO: number
  readonly MODE_NIGHT_YES: number
}

declare class NDKUiModeManager {
  protected constructor()
}

/** The UI mode manager of the activity. It already exists, so it is not constructed. */
declare const uiModeManager: NDKUiModeManager

export = uiModeManager
