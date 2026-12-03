import { Wrapper } from 'bare-jni-registry'
import NDKObject = require('./object')
import NDKResources = require('./resources')
import NDKTheme = require('./theme')
import NDKWindow = require('./window')

/** The activity the runtime started, as an `android.app.Activity`. */
interface NDKActivity extends NDKObject<NDKActivity.Events> {
  getResources(): NDKResources

  getTheme(): NDKTheme

  /**
   * Use the theme named `style` in `android.R.style`, such as `'Theme_DeviceDefault_DayNight'`.
   * Views made afterwards take their look from it. The same theme again does nothing.
   */
  setTheme(style: string): this

  getWindow(): NDKWindow

  /** Show `view` as the whole content of the activity. */
  setContentView(view: Wrapper): this
}

declare class NDKActivity {
  protected constructor()
}

declare namespace NDKActivity {
  export interface Events {
    /**
     * The configuration changed, for example because dark mode was turned on. Unlike the event of
     * a view, it is also emitted while no view is attached.
     */
    configurationChanged: [configuration: NDKResources.Configuration]
  }
}

/** The one activity of the app. It already exists, so it is not constructed. */
declare const activity: NDKActivity

export = activity
