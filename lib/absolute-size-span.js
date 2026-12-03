const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKAbsoluteSizeSpan extends NDKObject {
  _init(size, dip = false) {
    return binding.absoluteSizeSpanInit(Math.round(size), dip)
  }
}
