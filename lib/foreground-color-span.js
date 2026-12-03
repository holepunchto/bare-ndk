const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKForegroundColorSpan extends NDKObject {
  _init(color) {
    return binding.foregroundColorSpanInit(color | 0)
  }
}
