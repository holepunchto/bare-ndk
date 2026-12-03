const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKResources extends NDKObject {
  getDisplayMetrics() {
    return binding.resourcesDisplayMetrics(this._tag)
  }

  getConfiguration() {
    return binding.resourcesConfiguration(this._tag)
  }
}
