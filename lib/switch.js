const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKColorStateList = require('./color-state-list')
const NDKDrawable = require('./drawable')
const NDKView = require('./view')

module.exports = exports = class NDKSwitch extends NDKView {
  static _events = {
    checkedChanged: binding.SWITCH_EVENT_CHECKED_CHANGED,
    focusChanged: binding.SWITCH_EVENT_FOCUS_CHANGED
  }

  _init() {
    return binding.switchInit()
  }

  _eventMask(mask) {
    binding.switchEventMask(this._tag, mask)
  }

  get checked() {
    return binding.switchChecked(this._tag)
  }

  set checked(value) {
    binding.switchChecked(this._tag, value)
  }

  get thumbDrawable() {
    return wrap(NDKDrawable, binding.switchThumbDrawable(this._tag))
  }

  set thumbDrawable(value) {
    binding.switchThumbDrawable(this._tag, value === null ? null : adopt(value))
  }

  get trackDrawable() {
    return wrap(NDKDrawable, binding.switchTrackDrawable(this._tag))
  }

  set trackDrawable(value) {
    binding.switchTrackDrawable(this._tag, value === null ? null : adopt(value))
  }

  get thumbTintList() {
    return wrap(NDKColorStateList, binding.switchThumbTintList(this._tag))
  }

  set thumbTintList(value) {
    binding.switchThumbTintList(this._tag, value === null ? null : adopt(value))
  }

  get trackTintList() {
    return wrap(NDKColorStateList, binding.switchTrackTintList(this._tag))
  }

  set trackTintList(value) {
    binding.switchTrackTintList(this._tag, value === null ? null : adopt(value))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: NDKSwitch }
    }
  }
}
