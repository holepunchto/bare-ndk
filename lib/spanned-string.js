const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKSpannedString extends NDKObject {
  length() {
    return binding.charSequenceLength(this._tag)
  }

  toString() {
    return binding.charSequenceToString(this._tag)
  }
}
