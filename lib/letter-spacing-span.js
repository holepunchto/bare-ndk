const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKLetterSpacingSpan extends NDKObject {
  _init(spacing) {
    return binding.letterSpacingSpanInit(spacing)
  }
}
