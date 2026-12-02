import { Wrapper } from 'bare-jni-registry'
import NDKColorStateList = require('./color-state-list')
import NDKDrawable = require('./drawable')
import NDKView = require('./view')

/** An on and off switch, as an `android.widget.Switch`. */
interface NDKSwitch extends NDKView<NDKSwitch.Events> {
  checked: boolean

  get thumbDrawable(): NDKDrawable | null
  set thumbDrawable(value: Wrapper | null)

  get trackDrawable(): NDKDrawable | null
  set trackDrawable(value: Wrapper | null)

  get thumbTintList(): NDKColorStateList | null
  set thumbTintList(value: Wrapper | null)

  get trackTintList(): NDKColorStateList | null
  set trackTintList(value: Wrapper | null)
}

declare class NDKSwitch {
  constructor()
}

declare namespace NDKSwitch {
  export interface Events {
    /** `checked` changed. `checked` is 1 or 0. */
    checkedChanged: [checked: number]

    /** The switch got or lost the focus. `focused` is 1 or 0. */
    focusChanged: [focused: number]
  }
}

export = NDKSwitch
