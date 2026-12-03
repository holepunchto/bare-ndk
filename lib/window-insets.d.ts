import NDKObject = require('./object')

/** What covers the window, such as the system bars or the keyboard, as a `WindowInsets`. */
interface NDKWindowInsets extends NDKObject {
  /** How far the parts named by `mask`, `Type` flags combined with `|`, reach into the window. */
  getInsets(mask: number): { left: number; top: number; right: number; bottom: number }
}

declare class NDKWindowInsets {
  protected constructor()

  /** The parts that can cover a window, as `android.view.WindowInsets.Type`. */
  static readonly Type: {
    systemBars(): number
    displayCutout(): number
    ime(): number
  }
}

export = NDKWindowInsets
