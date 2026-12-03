const binding = require('../binding')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKAlertDialog extends NDKObject {
  static _events = {
    click: binding.ALERT_DIALOG_EVENT_CLICK,
    cancel: binding.ALERT_DIALOG_EVENT_CANCEL
  }

  _eventMask(mask) {
    binding.alertDialogEventMask(this._tag, mask)
  }

  show() {
    binding.alertDialogShow(this._tag)

    return this
  }

  cancel() {
    binding.alertDialogCancel(this._tag)

    return this
  }

  dismiss() {
    binding.alertDialogDismiss(this._tag)

    return this
  }
}

exports.Builder = class NDKAlertDialogBuilder extends NDKObject {
  _init() {
    return binding.alertDialogBuilderInit()
  }

  setTitle(title) {
    binding.alertDialogBuilderSetTitle(this._tag, title ?? undefined)

    return this
  }

  setMessage(message) {
    binding.alertDialogBuilderSetMessage(this._tag, message ?? undefined)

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
