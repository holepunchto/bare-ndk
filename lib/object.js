const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-jni-registry')
const observe = require('./events')
const { wrapped } = require('./wrap')

module.exports = exports = class NDKObject extends EventEmitter {
  constructor(...args) {
    super()

    this._retained = new Set()

    const created = args[0] === wrapped ? args[1] : this._init(...args)

    this._tag = typeof created === 'number' ? created : binding.adopt(created)

    this._token = binding.claim(this._tag, this)

    observe(this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  _init() {
    throw new TypeError(`${this.constructor.name} cannot be constructed directly`)
  }

  _eventMask(mask) {
    throw new Error(`${this.constructor.name} does not implement _eventMask`)
  }
}
