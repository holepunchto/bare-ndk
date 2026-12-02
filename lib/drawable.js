const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKDrawable extends NDKObject {
  get bounds() {
    return binding.drawableBounds(this._tag)
  }

  setBounds(left, top, right, bottom) {
    binding.drawableBounds(this._tag, left, top, right, bottom)

    return this
  }
}
