const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKColorStateList = require('./color-state-list')
const NDKDrawable = require('./drawable')
const NDKView = require('./view')

module.exports = exports = class NDKProgressBar extends NDKView {
  _init() {
    return binding.progressBarInit()
  }

  get indeterminate() {
    return binding.progressBarIndeterminate(this._tag)
  }

  set indeterminate(value) {
    binding.progressBarIndeterminate(this._tag, value)
  }

  get indeterminateDrawable() {
    return wrap(NDKDrawable, binding.progressBarIndeterminateDrawable(this._tag))
  }

  set indeterminateDrawable(value) {
    binding.progressBarIndeterminateDrawable(this._tag, value === null ? null : adopt(value))
  }

  get indeterminateTintList() {
    return wrap(NDKColorStateList, binding.progressBarIndeterminateTintList(this._tag))
  }

  set indeterminateTintList(value) {
    binding.progressBarIndeterminateTintList(this._tag, value === null ? null : adopt(value))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: NDKProgressBar }
    }
  }
}
