const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKColorStateList = require('./color-state-list')
const NDKView = require('./view')

module.exports = exports = class NDKImageView extends NDKView {
  _init() {
    return binding.imageViewInit()
  }

  get scaleType() {
    return binding.imageViewScaleType(this._tag)
  }

  set scaleType(value) {
    binding.imageViewScaleType(this._tag, value)
  }

  get imageTintList() {
    return wrap(NDKColorStateList, binding.imageViewImageTintList(this._tag))
  }

  set imageTintList(value) {
    binding.imageViewImageTintList(this._tag, value === null ? null : adopt(value))
  }

  setImageBitmap(bitmap) {
    binding.imageViewSetImageBitmap(this._tag, bitmap === null ? null : adopt(bitmap))

    return this
  }
}

exports.SCALE_TYPE = {
  MATRIX: 'MATRIX',
  FIT_XY: 'FIT_XY',
  FIT_START: 'FIT_START',
  FIT_CENTER: 'FIT_CENTER',
  FIT_END: 'FIT_END',
  CENTER: 'CENTER',
  CENTER_CROP: 'CENTER_CROP',
  CENTER_INSIDE: 'CENTER_INSIDE'
}
