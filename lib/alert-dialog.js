const binding = require('../binding')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKAlertDialog extends NDKObject {
  show() {
    binding.alertDialogShow(this._tag)

    return this
  }

  cancel() {
    binding.alertDialogCancel(this._tag)

    return this
  }
}

exports.Builder = class NDKAlertDialogBuilder extends NDKObject {
  _init() {
    return binding.alertDialogBuilderInit()
  }

  setTitle(title) {
    binding.alertDialogBuilderSetTitle(this._tag, title)

    return this
  }

  setMessage(message) {
    binding.alertDialogBuilderSetMessage(this._tag, message)

    return this
  }

  setPositiveButton(text) {
    binding.alertDialogBuilderSetPositiveButton(this._tag, text)

    return this
  }

  setNegativeButton(text) {
    binding.alertDialogBuilderSetNegativeButton(this._tag, text)

    return this
  }

  setNeutralButton(text) {
    binding.alertDialogBuilderSetNeutralButton(this._tag, text)

    return this
  }

  create() {
    return wrap(exports, binding.alertDialogBuilderCreate(this._tag))
  }
}

exports.BUTTON_POSITIVE = binding.DIALOG_INTERFACE_BUTTON_POSITIVE
exports.BUTTON_NEGATIVE = binding.DIALOG_INTERFACE_BUTTON_NEGATIVE
exports.BUTTON_NEUTRAL = binding.DIALOG_INTERFACE_BUTTON_NEUTRAL
