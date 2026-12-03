const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKSpannableStringBuilder = require('./spannable-string-builder')
const NDKSpannedString = require('./spanned-string')
const NDKTypeface = require('./typeface')
const TypedValue = require('./typed-value')
const NDKView = require('./view')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKTextView extends NDKView {
  _init() {
    return binding.textViewInit()
  }

  getText() {
    const text = binding.textViewGetText(this._tag)

    if (typeof text === 'string') return text

    const [tag, builder] = text

    return wrap(builder ? NDKSpannableStringBuilder : NDKSpannedString, tag)
  }

  setText(text) {
    binding.textViewSetText(this._tag, typeof text === 'string' ? text : adopt(text))

    return this
  }

  getLineHeight() {
    return binding.textViewGetLineHeight(this._tag)
  }

  setLineHeight(lineHeight) {
    binding.textViewSetLineHeight(this._tag, lineHeight)

    return this
  }

  getLineSpacingExtra() {
    return binding.textViewGetLineSpacingExtra(this._tag)
  }

  getLineSpacingMultiplier() {
    return binding.textViewGetLineSpacingMultiplier(this._tag)
  }

  setLineSpacing(add, multiplier) {
    binding.textViewSetLineSpacing(this._tag, add, multiplier)

    return this
  }

  getTextSize() {
    return binding.textViewGetTextSize(this._tag)
  }

  setTextSize(unit, size) {
    if (size === undefined) {
      size = unit
      unit = TypedValue.COMPLEX_UNIT_SP
    }

    binding.textViewSetTextSize(this._tag, unit, size)

    return this
  }

  getCurrentTextColor() {
    return binding.textViewGetCurrentTextColor(this._tag)
  }

  setTextColor(textColor) {
    binding.textViewSetTextColor(this._tag, textColor | 0)

    return this
  }

  getTypeface() {
    return wrap(NDKTypeface, binding.textViewGetTypeface(this._tag))
  }

  setTypeface(typeface) {
    binding.textViewSetTypeface(this._tag, adopt(typeface))

    return this
  }

  getGravity() {
    return binding.textViewGetGravity(this._tag)
  }

  setGravity(gravity) {
    binding.textViewSetGravity(this._tag, gravity)

    return this
  }

  getJustificationMode() {
    return binding.textViewGetJustificationMode(this._tag)
  }

  setJustificationMode(justificationMode) {
    binding.textViewSetJustificationMode(this._tag, justificationMode)

    return this
  }

  getMaxLines() {
    return binding.textViewGetMaxLines(this._tag)
  }

  setMaxLines(maxLines) {
    binding.textViewSetMaxLines(this._tag, maxLines)

    return this
  }

  getLineCount() {
    return binding.textViewGetLineCount(this._tag)
  }

  getEllipsize() {
    return binding.textViewGetEllipsize(this._tag)
  }

  setEllipsize(ellipsize) {
    validateNoNullBytes(ellipsize, 'ellipsize')

    binding.textViewSetEllipsize(this._tag, ellipsize)

    return this
  }

  getHint() {
    return binding.textViewGetHint(this._tag)
  }

  setHint(hint) {
    binding.textViewSetHint(this._tag, hint)

    return this
  }

  getCurrentHintTextColor() {
    return binding.textViewGetCurrentHintTextColor(this._tag)
  }

  setHintTextColor(hintTextColor) {
    binding.textViewSetHintTextColor(this._tag, hintTextColor | 0)

    return this
  }

  getInputType() {
    return binding.textViewGetInputType(this._tag)
  }

  setInputType(inputType) {
    binding.textViewSetInputType(this._tag, inputType)

    return this
  }

  getImeOptions() {
    return binding.textViewGetImeOptions(this._tag)
  }

  setImeOptions(imeOptions) {
    binding.textViewSetImeOptions(this._tag, imeOptions)

    return this
  }

  getSelectionStart() {
    return binding.textViewGetSelectionStart(this._tag)
  }

  getSelectionEnd() {
    return binding.textViewGetSelectionEnd(this._tag)
  }
}
