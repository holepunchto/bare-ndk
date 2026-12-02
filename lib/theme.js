const binding = require('../binding')
const NDKObject = require('./object')

module.exports = exports = class NDKTheme extends NDKObject {
  rebase() {
    binding.themeRebase(this._tag)

    return this
  }

  resolveAttribute(attribute, resolveRefs = true) {
    return binding.themeResolveAttribute(this._tag, attribute, resolveRefs)
  }
}
