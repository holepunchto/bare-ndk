const binding = require('../binding')
const { adopt } = require('./handle')
const NDKObject = require('./object')

module.exports = exports = class NDKTypefaceSpan extends NDKObject {
  _init(typeface) {
    this._retained.add(typeface)

    return binding.typefaceSpanInit(adopt(typeface))
  }
}
