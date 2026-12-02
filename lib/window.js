const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKWindow extends NDKObject {
  setBackgroundDrawableResource(resourceId) {
    binding.windowSetBackgroundDrawableResource(this._tag, resourceId)

    return this
  }
}
