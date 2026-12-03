const binding = require('../binding')
const wrap = require('./wrap')
const NDKObject = require('./object')

module.exports = exports = class NDKMotionEvent extends NDKObject {
  static obtain(downTime, eventTime, action, x, y, metaState) {
    return wrap(
      NDKMotionEvent,
      binding.motionEventObtain(downTime, eventTime, action, x, y, metaState)
    )
  }

  getAction() {
    return binding.motionEventGetAction(this._tag)
  }

  getX() {
    return binding.motionEventGetX(this._tag)
  }

  getY() {
    return binding.motionEventGetY(this._tag)
  }

  getDownTime() {
    return binding.motionEventGetDownTime(this._tag)
  }

  getEventTime() {
    return binding.motionEventGetEventTime(this._tag)
  }

  recycle() {
    binding.motionEventRecycle(this._tag)
  }
}

exports.ACTION_DOWN = 0
exports.ACTION_UP = 1
exports.ACTION_MOVE = 2
exports.ACTION_CANCEL = 3
