const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKTypeface = require('./typeface')
const TypedValue = require('./typed-value')
const NDKView = require('./view')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKTextView extends NDKView {
  _init() {
    return binding.textViewInit()
  }

  getText() {
    return binding.textViewText(this._tag)
  }

  setText(text) {
    binding.textViewText(this._tag, typeof text === 'string' ? text : adopt(text))

    return this
  }

  getLineHeight() {
    return binding.textViewLineHeight(this._tag)
  }

  setLineHeight(lineHeight) {
    binding.textViewLineHeight(this._tag, lineHeight)

    return this
  }

  getLineSpacingExtra() {
    return binding.textViewLineSpacingExtra(this._tag)
  }

  getLineSpacingMultiplier() {
    return binding.textViewLineSpacingMultiplier(this._tag)
  }

  setLineSpacing(add, multiplier) {
    binding.textViewLineSpacing(this._tag, add, multiplier)

    return this
  }

  getTextSize() {
    return binding.textViewTextSize(this._tag)
  }

  setTextSize(unit, size) {
    if (size === undefined) {
      size = unit
      unit = TypedValue.COMPLEX_UNIT_SP
    }

    binding.textViewTextSize(this._tag, unit, size)

    return this
  }

  getCurrentTextColor() {
    return binding.textViewTextColor(this._tag)
  }

  setTextColor(textColor) {
    binding.textViewTextColor(this._tag, textColor | 0)

    return this
  }

  getTypeface() {
    return wrap(NDKTypeface, binding.textViewTypeface(this._tag))
  }

  setTypeface(typeface) {
    binding.textViewTypeface(this._tag, adopt(typeface))

    return this
  }

  getGravity() {
    return binding.textViewGravity(this._tag)
  }

  setGravity(gravity) {
    binding.textViewGravity(this._tag, gravity)

    return this
  }

  getJustificationMode() {
    return binding.textViewJustificationMode(this._tag)
  }

  setJustificationMode(justificationMode) {
    binding.textViewJustificationMode(this._tag, justificationMode)

    return this
  }

  getMaxLines() {
    return binding.textViewMaxLines(this._tag)
  }

  setMaxLines(maxLines) {
    binding.textViewMaxLines(this._tag, maxLines)

    return this
  }

  getLineCount() {
    return binding.textViewLineCount(this._tag)
  }

  getEllipsize() {
    return binding.textViewEllipsize(this._tag)
  }

  setEllipsize(ellipsize) {
    validateNoNullBytes(ellipsize, 'ellipsize')

    binding.textViewEllipsize(this._tag, ellipsize ?? undefined)

    return this
  }
}
