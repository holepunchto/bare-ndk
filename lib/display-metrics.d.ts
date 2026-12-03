/** The fields of an `android.util.DisplayMetrics`. */
interface NDKDisplayMetrics {
  /** Physical pixels per density independent pixel. */
  density: number
  densityDpi: number
  scaledDensity: number
  widthPixels: number
  heightPixels: number
  xdpi: number
  ydpi: number
}

declare const NDKDisplayMetrics: {
  /** The density Android counts everything else against, in dots per inch. */
  readonly DENSITY_DEFAULT: 160
}

export = NDKDisplayMetrics
