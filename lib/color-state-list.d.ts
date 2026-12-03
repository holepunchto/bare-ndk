import NDKObject = require('./object')

/** Colours for the states of a view, as an `android.content.res.ColorStateList`. */
interface NDKColorStateList extends NDKObject {
  /** The colour for a state that has none of its own. */
  getDefaultColor(): number
}

declare class NDKColorStateList {
  protected constructor()

  /** A list with one colour for every state. */
  static valueOf(color: number): NDKColorStateList
}

export = NDKColorStateList
