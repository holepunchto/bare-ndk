const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKContext = require('./context')
const NDKResources = require('./resources')
const NDKTheme = require('./theme')
const NDKWindow = require('./window')
const { validateNoNullBytes } = require('./validate')

module.exports = exports = new (class NDKActivity extends NDKContext {
  static _events = {
    configurationChanged: binding.ACTIVITY_EVENT_CONFIGURATION_CHANGED
  }

  _init() {
    return binding.activityInit()
  }

  _eventMask(mask) {
    binding.activityEventMask(this._tag, mask)
  }

  getResources() {
    return wrap(NDKResources, binding.activityGetResources(this._tag))
  }

  getTheme() {
    return wrap(NDKTheme, binding.activityGetTheme(this._tag))
  }

  setTheme(style) {
    validateNoNullBytes(style, 'style')

    binding.activitySetTheme(this._tag, style)
    return this
  }

  getWindow() {
    return wrap(NDKWindow, binding.activityGetWindow(this._tag))
  }

  setContentView(view) {
    binding.activitySetContentView(this._tag, adopt(view))
    this._retained.add(view)
    return this
  }
})()
