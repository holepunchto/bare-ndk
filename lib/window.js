const binding = require('../binding')
const NDKObject = require('./object')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKWindow extends NDKObject {
  setBackgroundDrawableResource(resource) {
    validateNoNullBytes(resource, 'resource')

    binding.windowSetBackgroundDrawableResource(this._tag, resource)

    return this
  }
}
