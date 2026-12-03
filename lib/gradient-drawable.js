const binding = require('../binding')
const NDKDrawable = require('./drawable')

module.exports = exports = class NDKGradientDrawable extends NDKDrawable {
  _init() {
    return binding.gradientDrawableInit()
  }

  setColor(color) {
    binding.gradientDrawableSetColor(this._tag, color | 0)
    return this
  }

  setCornerRadius(radius) {
    binding.gradientDrawableSetCornerRadius(this._tag, radius)
    return this
  }

  setCornerRadii(radii) {
    binding.gradientDrawableSetCornerRadii(this._tag, radii)
    return this
  }

  setStroke(width, color, dashWidth, dashGap) {
    if (dashWidth === undefined) binding.gradientDrawableSetStroke(this._tag, width, color | 0)
    else binding.gradientDrawableSetDashedStroke(this._tag, width, color | 0, dashWidth, dashGap)

    return this
  }
}
