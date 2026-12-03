const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKWindowInsets extends NDKObject {
  getInsets(mask) {
    return binding.windowInsetsGetInsets(this._tag, mask)
  }
}

exports.Type = {
  systemBars() {
    return binding.WINDOW_INSETS_TYPE_SYSTEM_BARS
  },

  displayCutout() {
    return binding.WINDOW_INSETS_TYPE_DISPLAY_CUTOUT
  },

  ime() {
    return binding.WINDOW_INSETS_TYPE_IME
  }
}
