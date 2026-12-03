import { Wrapper } from 'bare-jni-registry'
import NDKColorStateList = require('./color-state-list')
import NDKDrawable = require('./drawable')
import NDKTextView = require('./text-view')

/** An on and off switch, as an `android.widget.Switch`. */
interface NDKSwitch extends NDKTextView<NDKSwitch.Events> {
  isChecked(): boolean

  setChecked(checked: boolean): this

  getThumbDrawable(): NDKDrawable | null
  setThumbDrawable(thumbDrawable: Wrapper | null): this

  getTrackDrawable(): NDKDrawable | null
  setTrackDrawable(trackDrawable: Wrapper | null): this

  getThumbTintList(): NDKColorStateList | null
  setThumbTintList(thumbTintList: Wrapper | null): this

  getTrackTintList(): NDKColorStateList | null
  setTrackTintList(trackTintList: Wrapper | null): this
}

declare class NDKSwitch {
  constructor()
}

declare namespace NDKSwitch {
  export interface Events {
    /** `checked` changed. `checked` is 1 or 0. */
    checkedChanged: [checked: number]

    /**
     * The switch got or lost the focus. `focused` is 1 or 0, `direction` is a `View.FOCUS_*`
     * constant or 0, and `previous` is where the focus was before, or `null`.
     */
    focusChanged: [
      focused: number,
      direction: number,
      previous: { left: number; top: number; right: number; bottom: number } | null
    ]
  }
}

export = NDKSwitch
