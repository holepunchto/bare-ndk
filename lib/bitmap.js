const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKBitmap extends NDKObject {
  getWidth() {
    return binding.bitmapGetWidth(this._tag)
  }

  getHeight() {
    return binding.bitmapGetHeight(this._tag)
  }

  getDensity() {
    return binding.bitmapGetDensity(this._tag)
  }

  setDensity(density) {
    binding.bitmapSetDensity(this._tag, density)

    return this
  }
}
