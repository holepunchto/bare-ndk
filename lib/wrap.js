const binding = require('../binding')

const wrapped = Symbol('wrapped')

module.exports = exports = function wrap(Class, tag) {
  if (tag === null) return null

  return binding.wrapper(tag) || new Class(wrapped, tag)
}

exports.wrapped = wrapped
