const binding = require('../binding')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKColorStateList extends NDKObject {
  static valueOf(color) {
    return wrap(NDKColorStateList, binding.colorStateListValueOf(color | 0))
  }

  getDefaultColor() {
    return binding.colorStateListGetDefaultColor(this._tag)
  }
}
