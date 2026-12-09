const binding = require('../binding')
const NDKObject = require('./object')
const wrap = require('./wrap')
const NDKFile = require('./file')
const NDKResources = require('./resources')
const NDKTheme = require('./theme')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKContext extends NDKObject {
  getResources() {
    return wrap(NDKResources, binding.contextGetResources(this._tag))
  }

  getTheme() {
    return wrap(NDKTheme, binding.contextGetTheme(this._tag))
  }

  setTheme(style) {
    validateNoNullBytes(style, 'style')

    binding.contextSetTheme(this._tag, style)
    return this
  }

  getFilesDir() {
    return wrap(NDKFile, binding.contextGetFilesDir(this._tag))
  }
}
