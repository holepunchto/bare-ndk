const binding = require('../binding')
const registry = require('bare-jni-registry')

// Bindings take `undefined` where Java takes `null`.
exports.adopt = function adopt(object) {
  return registry.adopt(binding, object) ?? undefined
}
