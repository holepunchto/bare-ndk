const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKDrawable extends NDKObject {
  getBounds() {
    return binding.drawableGetBounds(this._tag)
  }

  setBounds(left, top, right, bottom) {
    binding.drawableSetBounds(this._tag, left, top, right, bottom)

    return this
  }
}
