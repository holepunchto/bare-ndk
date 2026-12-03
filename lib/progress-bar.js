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

  isIndeterminate() {
    return binding.progressBarIsIndeterminate(this._tag)
  }

  setIndeterminate(indeterminate) {
    binding.progressBarSetIndeterminate(this._tag, indeterminate)

    return this
  }

  getIndeterminateDrawable() {
    return wrap(NDKDrawable, binding.progressBarGetIndeterminateDrawable(this._tag))
  }

  setIndeterminateDrawable(indeterminateDrawable) {
    binding.progressBarSetIndeterminateDrawable(this._tag, adopt(indeterminateDrawable))

    return this
  }

  getIndeterminateTintList() {
    return wrap(NDKColorStateList, binding.progressBarGetIndeterminateTintList(this._tag))
  }

  setIndeterminateTintList(indeterminateTintList) {
    binding.progressBarSetIndeterminateTintList(this._tag, adopt(indeterminateTintList))

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: NDKProgressBar }
    }
  }
}
