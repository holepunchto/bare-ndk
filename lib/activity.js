const binding = require('../binding')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const NDKContext = require('./context')
const { validateNoNullBytes } = require('./validate')
const NDKWindow = require('./window')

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

  getWindow() {
    return wrap(NDKWindow, binding.activityGetWindow(this._tag))
  }

  openURL(url) {
    validateNoNullBytes(url, 'url')

    return binding.activityOpenURL(this._tag, url)
  }

  setContentView(view) {
    binding.activitySetContentView(this._tag, adopt(view))
    this._retained.add(view)
    return this
  }
})()
