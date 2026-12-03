const binding = require('../binding')
const NDKObject = require('./object')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = class NDKTheme extends NDKObject {
  rebase() {
    binding.themeRebase(this._tag)

    return this
  }

  resolveAttribute(attribute, resolveRefs = true) {
    validateNoNullBytes(attribute, 'attribute')

    return binding.themeResolveAttribute(this._tag, attribute, resolveRefs)
  }
}
