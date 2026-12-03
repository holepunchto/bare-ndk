const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKColorStateList = require('./color-state-list')
const NDKDrawable = require('./drawable')
const NDKTextView = require('./text-view')

module.exports = exports = class NDKSwitch extends NDKTextView {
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

  isChecked() {
    return binding.switchChecked(this._tag)
  }

  setChecked(checked) {
    binding.switchChecked(this._tag, checked)

    return this
  }

  getThumbDrawable() {
    return wrap(NDKDrawable, binding.switchThumbDrawable(this._tag))
  }

  setThumbDrawable(thumbDrawable) {
    binding.switchThumbDrawable(this._tag, adopt(thumbDrawable))

    return this
  }

  getTrackDrawable() {
    return wrap(NDKDrawable, binding.switchTrackDrawable(this._tag))
  }

  setTrackDrawable(trackDrawable) {
    binding.switchTrackDrawable(this._tag, adopt(trackDrawable))

    return this
  }

  getThumbTintList() {
    return wrap(NDKColorStateList, binding.switchThumbTintList(this._tag))
  }

  setThumbTintList(thumbTintList) {
    binding.switchThumbTintList(this._tag, adopt(thumbTintList))

    return this
  }

  getTrackTintList() {
    return wrap(NDKColorStateList, binding.switchTrackTintList(this._tag))
  }

  setTrackTintList(trackTintList) {
    binding.switchTrackTintList(this._tag, adopt(trackTintList))

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: NDKSwitch }
    }
  }
}
