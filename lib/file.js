const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKFile extends NDKObject {
  getAbsolutePath() {
    return binding.fileGetAbsolutePath(this._tag)
  }
}
