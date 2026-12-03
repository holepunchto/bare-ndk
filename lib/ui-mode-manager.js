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

exports.MODE_NIGHT_AUTO = binding.UI_MODE_MANAGER_MODE_NIGHT_AUTO
exports.MODE_NIGHT_CUSTOM = binding.UI_MODE_MANAGER_MODE_NIGHT_CUSTOM
exports.MODE_NIGHT_NO = binding.UI_MODE_MANAGER_MODE_NIGHT_NO
exports.MODE_NIGHT_YES = binding.UI_MODE_MANAGER_MODE_NIGHT_YES
