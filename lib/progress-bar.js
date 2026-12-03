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
    return binding.progressBarIndeterminate(this._tag)
  }

  setIndeterminate(indeterminate) {
    binding.progressBarIndeterminate(this._tag, indeterminate)

    return this
  }

  getIndeterminateDrawable() {
    return wrap(NDKDrawable, binding.progressBarIndeterminateDrawable(this._tag))
  }

  setIndeterminateDrawable(indeterminateDrawable) {
    binding.progressBarIndeterminateDrawable(this._tag, adopt(indeterminateDrawable))

    return this
  }

  getIndeterminateTintList() {
    return wrap(NDKColorStateList, binding.progressBarIndeterminateTintList(this._tag))
  }

  setIndeterminateTintList(indeterminateTintList) {
    binding.progressBarIndeterminateTintList(this._tag, adopt(indeterminateTintList))

    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: NDKProgressBar }
    }
  }
}
