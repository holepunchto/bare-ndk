import { Wrapper } from 'bare-jni-registry'
import NDKColorStateList = require('./color-state-list')
import NDKDrawable = require('./drawable')
import NDKView = require('./view')

/** A progress indicator, as an `android.widget.ProgressBar`. */
interface NDKProgressBar extends NDKView {
  /** Whether the bar spins instead of showing an amount. */
  isIndeterminate(): boolean

  setIndeterminate(indeterminate: boolean): this

  getIndeterminateDrawable(): NDKDrawable | null
  setIndeterminateDrawable(indeterminateDrawable: Wrapper | null): this

  /** The tint of the spinning bar, or `null` for the colour of the theme. */
  getIndeterminateTintList(): NDKColorStateList | null
  setIndeterminateTintList(indeterminateTintList: Wrapper | null): this
}

declare class NDKProgressBar {
  constructor()
}

export = NDKProgressBar
