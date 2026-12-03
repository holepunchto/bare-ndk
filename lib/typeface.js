const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKTypeface extends NDKObject {
  // With `italic`, the second argument is a weight rather than one of the four
  // styles.
  static create(family, style, italic) {
    if (italic !== undefined) {
      return wrap(
        NDKTypeface,
        binding.typefaceCreateFromTypefaceWithWeight(adopt(family), style, italic)
      )
    }

    if (typeof family === 'string' || family === null) {
      return wrap(NDKTypeface, binding.typefaceCreate(family, style))
    }

    return wrap(NDKTypeface, binding.typefaceCreateFromTypeface(adopt(family), style))
  }
}

exports.NORMAL = 0
exports.BOLD = 1
exports.ITALIC = 2
exports.BOLD_ITALIC = 3
