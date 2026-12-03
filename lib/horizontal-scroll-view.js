const binding = require('../binding')
const NDKViewGroup = require('./view-group')

module.exports = exports = class NDKHorizontalScrollView extends NDKViewGroup {
  static _events = {
    ...super._events,
    scrollChanged: binding.SCROLL_VIEW_EVENT_SCROLL_CHANGED
  }

  _init() {
    return binding.horizontalScrollViewInit()
  }
}
