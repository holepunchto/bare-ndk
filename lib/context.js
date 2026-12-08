const binding = require('../binding')
const NDKObject = require('./object')
const wrap = require('./wrap')
const NDKFile = require('./file')

module.exports = exports = class NDKContext extends NDKObject {
  getFilesDir() {
    return wrap(NDKFile, binding.contextGetFilesDir(this._tag))
  }
}
