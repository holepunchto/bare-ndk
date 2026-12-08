import NDKObject = require('./object')
import NDKFile = require('./file')
import NDKResources = require('./resources')
import NDKTheme = require('./theme')

/** The base of every context, as an `android.content.Context`. */
interface NDKContext<M extends Record<keyof M, unknown[]> = {}> extends NDKObject<M> {
  getResources(): NDKResources

  getTheme(): NDKTheme

  /**
   * Use the theme named `style` in `android.R.style`, such as `'Theme_DeviceDefault_DayNight'`,
   * or with a resource id that Android returned. Views made afterwards take their look from it.
   * The same theme again does nothing.
   */
  setTheme(style: string | number): this

  getFilesDir(): NDKFile
}

declare class NDKContext<M extends Record<keyof M, unknown[]> = {}> {
  protected constructor()
}

export = NDKContext
