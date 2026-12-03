const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = new (class NDKUiModeManager extends NDKObject {
  _init() {
    return binding.uiModeManagerInit()
  }

  setApplicationNightMode(mode) {
    binding.uiModeManagerSetApplicationNightMode(this._tag, mode)

    return this
  }
})()

exports.MODE_NIGHT_AUTO = 0
exports.MODE_NIGHT_CUSTOM = 3
exports.MODE_NIGHT_NO = 1
exports.MODE_NIGHT_YES = 2
