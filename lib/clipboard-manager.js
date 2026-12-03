const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKObject = require('./object')
const NDKClipData = require('./clip-data')

module.exports = exports = new (class NDKClipboardManager extends NDKObject {
  _init() {
    return binding.clipboardManagerInit()
  }

  setPrimaryClip(clip) {
    binding.clipboardManagerSetPrimaryClip(this._tag, adopt(clip))

    return this
  }

  getPrimaryClip() {
    return wrap(NDKClipData, binding.clipboardManagerGetPrimaryClip(this._tag))
  }

  hasPrimaryClip() {
    return binding.clipboardManagerHasPrimaryClip(this._tag)
  }

  clearPrimaryClip() {
    binding.clipboardManagerClearPrimaryClip(this._tag)

    return this
  }
})()
