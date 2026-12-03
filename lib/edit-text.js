const binding = require('../binding')
const NDKTextView = require('./text-view')

module.exports = exports = class NDKEditText extends NDKTextView {
  static _events = {
    textChanged: binding.EDIT_TEXT_EVENT_TEXT_CHANGED,
    selectionChanged: binding.EDIT_TEXT_EVENT_SELECTION_CHANGED,
    focusChanged: binding.EDIT_TEXT_EVENT_FOCUS_CHANGED,
    editorAction: binding.EDIT_TEXT_EVENT_EDITOR_ACTION
  }

  _init() {
    return binding.editTextInit()
  }

  _eventMask(mask) {
    binding.editTextEventMask(this._tag, mask)
  }

  getHint() {
    return binding.editTextHint(this._tag)
  }

  setHint(hint) {
    binding.editTextHint(this._tag, hint ?? undefined)

    return this
  }

  getCurrentHintTextColor() {
    return binding.editTextHintTextColor(this._tag)
  }

  setHintTextColor(hintTextColor) {
    binding.editTextHintTextColor(this._tag, hintTextColor | 0)

    return this
  }

  getInputType() {
    return binding.editTextInputType(this._tag)
  }

  setInputType(inputType) {
    binding.editTextInputType(this._tag, inputType)

    return this
  }

  getImeOptions() {
    return binding.editTextImeOptions(this._tag)
  }

  setImeOptions(imeOptions) {
    binding.editTextImeOptions(this._tag, imeOptions)

    return this
  }

  getSelectionStart() {
    return binding.editTextSelectionStart(this._tag)
  }

  getSelectionEnd() {
    return binding.editTextSelectionEnd(this._tag)
  }

  setSelection(start, stop) {
    if (stop === undefined) binding.editTextSetSelection(this._tag, start)
    else binding.editTextSetSelection(this._tag, start, stop)

    return this
  }

  requestFocus() {
    return binding.editTextFocus(this._tag, true)
  }

  clearFocus() {
    binding.editTextFocus(this._tag, false)

    return this
  }
}
