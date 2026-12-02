import NDKObject = require('./object')

/** The theme of the activity, as an `android.content.res.Resources.Theme`. */
interface NDKTheme extends NDKObject {
  /** Resolve the theme again against the current configuration, such as after a night mode change. */
  rebase(): this

  /**
   * The value the theme gives an attribute, by its name in `android.R.attr`, such as
   * `'colorAccent'`, or `null` if it gives none. For a colour, `data` is the colour.
   */
  resolveAttribute(attribute: string, resolveRefs?: boolean): NDKTheme.TypedValue | null
}

declare class NDKTheme {
  protected constructor()
}

declare namespace NDKTheme {
  /** The fields of an `android.util.TypedValue`. */
  export interface TypedValue {
    type: number
    data: number
    resourceId: number
  }
}

export = NDKTheme
