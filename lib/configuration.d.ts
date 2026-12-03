/** The fields of an `android.content.res.Configuration`. */
interface NDKConfiguration {
  densityDpi: number
  fontScale: number
  orientation: number
  screenWidthDp: number
  screenHeightDp: number
  smallestScreenWidthDp: number
  uiMode: number
}

/** The night bits of `uiMode`. Mask with `UI_MODE_NIGHT_MASK` before comparing. */
declare const NDKConfiguration: {
  readonly UI_MODE_NIGHT_MASK: number
  readonly UI_MODE_NIGHT_UNDEFINED: number
  readonly UI_MODE_NIGHT_NO: number
  readonly UI_MODE_NIGHT_YES: number
}

export = NDKConfiguration
