import NDKObject = require('./object')
import NDKTypedValue = require('./typed-value')

/** The theme of the activity, as an `android.content.res.Resources.Theme`. */
interface NDKTheme extends NDKObject {
  /** Resolve the theme again against the current configuration, such as after a night mode change. */
  rebase(): this

  /**
   * The value the theme gives an attribute, by its name in `android.R.attr`, such as
   * `'colorAccent'`, or by a resource id that Android returned. `null` if the theme gives none.
   * For a colour, `data` is the colour.
   */
  resolveAttribute(attribute: string | number, resolveRefs: boolean): NDKTypedValue | null
}

declare class NDKTheme {
  protected constructor()
}

export = NDKTheme
