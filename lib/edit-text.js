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

  get hint() {
    return binding.editTextHint(this._tag)
  }

  set hint(value) {
    binding.editTextHint(this._tag, value)
  }

  get hintTextColor() {
    return binding.editTextHintTextColor(this._tag)
  }

  set hintTextColor(value) {
    binding.editTextHintTextColor(this._tag, value | 0)
  }

  get inputType() {
    return binding.editTextInputType(this._tag)
  }

  set inputType(value) {
    binding.editTextInputType(this._tag, value)
  }

  get imeOptions() {
    return binding.editTextImeOptions(this._tag)
  }

  set imeOptions(value) {
    binding.editTextImeOptions(this._tag, value)
  }

  get selectionStart() {
    return binding.editTextSelectionStart(this._tag)
  }

  get selectionEnd() {
    return binding.editTextSelectionEnd(this._tag)
  }

  setSelection(start, stop) {
    if (stop === undefined) binding.editTextSetSelection(this._tag, start)
    else binding.editTextSetSelection(this._tag, start, stop)

    return this
  }

  requestFocus() {
    binding.editTextFocus(this._tag, true)

    return this
  }

  clearFocus() {
    binding.editTextFocus(this._tag, false)

    return this
  }
}

exports.INPUT_TYPE = {
  MASK_CLASS: 0x0000000f,
  CLASS_TEXT: 0x00000001,
  CLASS_NUMBER: 0x00000002,
  CLASS_PHONE: 0x00000003,
  NUMBER_FLAG_DECIMAL: 0x00002000,
  TEXT_FLAG_CAP_SENTENCES: 0x00004000,
  TEXT_FLAG_CAP_WORDS: 0x00002000,
  TEXT_FLAG_CAP_CHARACTERS: 0x00001000,
  TEXT_FLAG_NO_SUGGESTIONS: 0x00080000,
  TEXT_FLAG_MULTI_LINE: 0x00020000,
  TEXT_VARIATION_PASSWORD: 0x00000080,
  TEXT_VARIATION_EMAIL_ADDRESS: 0x00000020,
  TEXT_VARIATION_URI: 0x00000010
}

exports.IME_OPTIONS = {
  ACTION_UNSPECIFIED: 0x00000000,
  ACTION_DONE: 0x00000006,
  ACTION_GO: 0x00000002,
  ACTION_NEXT: 0x00000005,
  ACTION_SEARCH: 0x00000003,
  ACTION_SEND: 0x00000004
}
