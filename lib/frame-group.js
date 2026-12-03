const binding = require('../binding')
const { adopt } = require('./handle')
const NDKViewGroup = require('./view-group')
const NDKWindowInsets = require('./window-insets')

module.exports = exports = class NDKFrameGroup extends NDKViewGroup {
  static _events = {
    ...super._events,
    sizeChanged: binding.FRAME_GROUP_EVENT_SIZE_CHANGED,
    down: binding.FRAME_GROUP_EVENT_DOWN,
    move: binding.FRAME_GROUP_EVENT_MOVE,
    up: binding.FRAME_GROUP_EVENT_UP,
    cancel: binding.FRAME_GROUP_EVENT_CANCEL,
    applyWindowInsets: binding.FRAME_GROUP_EVENT_APPLY_WINDOW_INSETS,
    configurationChanged: binding.FRAME_GROUP_EVENT_CONFIGURATION_CHANGED
  }

  static _eventClasses = {
    applyWindowInsets: [NDKWindowInsets]
  }

  _init() {
    return binding.frameGroupInit()
  }

  setFrame(child, x, y, width, height) {
    binding.frameGroupSetFrame(this._tag, adopt(child), x, y, width, height)
    return this
  }
}
