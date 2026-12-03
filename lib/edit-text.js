const binding = require('../binding')
const NDKSpannableStringBuilder = require('./spannable-string-builder')
const NDKTextView = require('./text-view')

module.exports = exports = class NDKEditText extends NDKTextView {
  static _events = {
    ...super._events,
    textChanged: binding.EDIT_TEXT_EVENT_TEXT_CHANGED,
    selectionChanged: binding.EDIT_TEXT_EVENT_SELECTION_CHANGED,
    editorAction: binding.EDIT_TEXT_EVENT_EDITOR_ACTION
  }

  static _eventClasses = {
    textChanged: [NDKSpannableStringBuilder]
  }

  _init() {
    return binding.editTextInit()
  }

  setSelection(start, stop) {
    if (stop === undefined) binding.editTextSetSelection(this._tag, start)
    else binding.editTextSetSelectionRange(this._tag, start, stop)

    return this
  }
}
