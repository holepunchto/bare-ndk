const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKTypeface extends NDKObject {
  // Starting from another typeface, the second argument is a weight rather
  // than one of the four styles.
  static create(family, style = exports.NORMAL, italic = false) {
    if (typeof family === 'string' || family === null) {
      return wrap(NDKTypeface, binding.typefaceCreate(family, style))
    }

    return wrap(NDKTypeface, binding.typefaceCreateFromTypeface(adopt(family), style, italic))
  }
}

exports.NORMAL = 0
exports.BOLD = 1
exports.ITALIC = 2
exports.BOLD_ITALIC = 3
