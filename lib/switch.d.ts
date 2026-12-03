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
    /** `checked` changed. */
    checkedChanged: [checked: boolean]
  }
}

export = NDKSwitch
