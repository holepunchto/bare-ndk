const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKColorStateList = require('./color-state-list')
const NDKView = require('./view')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKImageView extends NDKView {
  _init() {
    return binding.imageViewInit()
  }

  getScaleType() {
    return binding.imageViewGetScaleType(this._tag)
  }

  setScaleType(scaleType) {
    validateNoNullBytes(scaleType, 'scaleType')

    binding.imageViewSetScaleType(this._tag, scaleType)

    return this
  }

  getImageTintList() {
    return wrap(NDKColorStateList, binding.imageViewGetImageTintList(this._tag))
  }

  setImageTintList(imageTintList) {
    binding.imageViewSetImageTintList(this._tag, adopt(imageTintList))

    return this
  }

  setImageBitmap(bitmap) {
    binding.imageViewSetImageBitmap(this._tag, adopt(bitmap))

    return this
  }
}

exports.ScaleType = {
  MATRIX: 'MATRIX',
  FIT_XY: 'FIT_XY',
  FIT_START: 'FIT_START',
  FIT_CENTER: 'FIT_CENTER',
  FIT_END: 'FIT_END',
  CENTER: 'CENTER',
  CENTER_CROP: 'CENTER_CROP',
  CENTER_INSIDE: 'CENTER_INSIDE'
}
