import NDKObject = require('./object')

/** An image in memory, as an `android.graphics.Bitmap`. */
interface NDKBitmap extends NDKObject {
  getWidth(): number

  getHeight(): number

  /** The density the image was made for, in dots per inch. */
  getDensity(): number

  setDensity(density: number): this
}

declare class NDKBitmap {
  protected constructor()
}

export = NDKBitmap
