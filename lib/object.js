const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-jni-registry')
const observe = require('./events')
const wrap = require('./wrap')

module.exports = exports = class NDKObject extends EventEmitter {
  constructor(...args) {
    super()

    this._retained = new Set()

    const created = args[0] === wrap.wrapped ? args[1] : this._init(...args)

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
    binding.observableSetEvents(this._tag, mask)
  }

  // Java objects arrive as tags, so an event that passes one names its class in
  // `_eventClasses`, by argument.
  _dispatch(name, ...args) {
    const classes = this.constructor._eventClasses?.[name] ?? []

    for (let i = 0; i < classes.length; i++) {
      if (classes[i]) args[i] = wrap(classes[i], args[i])
    }

    this.emit(name, ...args)
  }
}
