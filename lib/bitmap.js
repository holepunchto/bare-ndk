const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKBitmap extends NDKObject {
  getWidth() {
    return binding.bitmapWidth(this._tag)
  }

  getHeight() {
    return binding.bitmapHeight(this._tag)
  }

  getDensity() {
    return binding.bitmapDensity(this._tag)
  }

  setDensity(density) {
    binding.bitmapDensity(this._tag, density)

    return this
  }
}
