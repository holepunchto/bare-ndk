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

  setSelection(start, stop) {
    if (stop === undefined) binding.editTextSetSelection(this._tag, start)
    else binding.editTextSetSelectionRange(this._tag, start, stop)

    return this
  }
}
