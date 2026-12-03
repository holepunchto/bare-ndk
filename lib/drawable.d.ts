import NDKObject = require('./object')

/** Something that can be drawn, such as a background, as an `android.graphics.drawable.Drawable`. */
interface NDKDrawable extends NDKObject {
  /** Where the drawable draws, in the coordinates of what draws it. */
  getBounds(): { left: number; top: number; right: number; bottom: number }

  setBounds(left: number, top: number, right: number, bottom: number): this
}

declare class NDKDrawable {
  protected constructor()
}

export = NDKDrawable
