const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKObject = require('./object')
const NDKResources = require('./resources')
const NDKTheme = require('./theme')
const NDKWindow = require('./window')

module.exports = exports = new (class NDKActivity extends NDKObject {
  static _events = {
    configurationChanged: binding.ACTIVITY_EVENT_CONFIGURATION_CHANGED
  }

  _init() {
    return binding.activityInit()
  }

  _eventMask(mask) {
    binding.activityEventMask(this._tag, mask)
  }

  get resources() {
    return wrap(NDKResources, binding.activityResources(this._tag))
  }

  get theme() {
    return wrap(NDKTheme, binding.activityTheme(this._tag))
  }

  setTheme(style) {
    binding.activitySetTheme(this._tag, style)
    return this
  }

  get window() {
    return wrap(NDKWindow, binding.activityWindow(this._tag))
  }

  setContentView(view) {
    binding.activitySetContentView(this._tag, adopt(view))
    this._retained.add(view)
    return this
  }
})()
