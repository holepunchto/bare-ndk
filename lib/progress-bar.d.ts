import { Wrapper } from 'bare-jni-registry'
import NDKColorStateList = require('./color-state-list')
import NDKDrawable = require('./drawable')
import NDKView = require('./view')

/** A progress indicator, as an `android.widget.ProgressBar`. */
interface NDKProgressBar extends NDKView {
  /** Whether the bar spins instead of showing an amount. */
  indeterminate: boolean

  get indeterminateDrawable(): NDKDrawable | null
  set indeterminateDrawable(value: Wrapper | null)

  /** The tint of the spinning bar, or `null` for the colour of the theme. */
  get indeterminateTintList(): NDKColorStateList | null
  set indeterminateTintList(value: Wrapper | null)
}

declare class NDKProgressBar {
  constructor()
}

export = NDKProgressBar
