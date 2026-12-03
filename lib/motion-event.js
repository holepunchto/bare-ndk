const binding = require('../binding')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKMotionEvent extends NDKObject {
  static obtain(downTime, eventTime, action, x, y, metaState = 0) {
    return wrap(
      NDKMotionEvent,
      binding.motionEventObtain(downTime, eventTime, action, x, y, metaState)
    )
  }

  getAction() {
    return binding.motionEventAction(this._tag)
  }

  getX() {
    return binding.motionEventX(this._tag)
  }

  getY() {
    return binding.motionEventY(this._tag)
  }

  getDownTime() {
    return binding.motionEventDownTime(this._tag)
  }

  getEventTime() {
    return binding.motionEventEventTime(this._tag)
  }

  recycle() {
    binding.motionEventRecycle(this._tag)
  }
}

exports.ACTION_DOWN = binding.MOTION_EVENT_ACTION_DOWN
exports.ACTION_UP = binding.MOTION_EVENT_ACTION_UP
exports.ACTION_MOVE = binding.MOTION_EVENT_ACTION_MOVE
exports.ACTION_CANCEL = binding.MOTION_EVENT_ACTION_CANCEL
