const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKResources extends NDKObject {
  getDisplayMetrics() {
    return binding.resourcesGetDisplayMetrics(this._tag)
  }

  getConfiguration() {
    return binding.resourcesGetConfiguration(this._tag)
  }
}
