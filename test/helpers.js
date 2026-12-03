const {
  Activity,
  Choreographer,
  FrameCallback,
  FrameGroup,
  MotionEvent,
  SystemClock,
  View
} = require('..')

// Android reaches a frame callback weakly, so one still waiting is kept here.
const waiting = new Set()

// The frame after the next one only starts once the next one, which has every
// change made before the call, has been laid out and drawn.
exports.afterAnimationFrame = function afterAnimationFrame() {
  const choreographer = Choreographer.getInstance()
  const callback = new FrameCallback()

  let frames = 2

  waiting.add(callback)

  return new Promise((resolve) => {
    callback.on('frame', () => {
      if (--frames > 0) return choreographer.postFrameCallback(callback)

      waiting.delete(callback)
      resolve()
    })

    choreographer.postFrameCallback(callback)
  })
}

// Touches are dispatched to the root view, at the point of the view they are
// meant for.
exports.Pointer = class Pointer {
  constructor() {
    this._root = null
    this._downTime = 0
    this._x = 0
    this._y = 0
  }

  async down(view, x, y) {
    if (this._root !== null) throw new Error('Pointer is already down')

    this._downTime = SystemClock.uptimeMillis()
    this._dispatch(MotionEvent.ACTION_DOWN, view, x, y)

    await exports.afterAnimationFrame()
  }

  async move(view, x, y) {
    if (this._root === null) throw new Error('Pointer is not down')

    this._dispatch(MotionEvent.ACTION_MOVE, view, x, y)

    await exports.afterAnimationFrame()
  }

  async up() {
    if (this._root === null) throw new Error('Pointer is not down')

    this._send(MotionEvent.ACTION_UP)
    this._root = null

    await exports.afterAnimationFrame()
  }

  async tap(view, x, y) {
    await this.down(view, x, y)
    await this.up()
  }

  destroy() {
    if (this._root !== null) this._send(MotionEvent.ACTION_UP)

    this._root = null
  }

  _dispatch(action, view, x = view.getWidth() / 2, y = view.getHeight() / 2) {
    const root = view.getRootView()
    const [hereX, hereY] = view.getLocationInWindow()
    const [thereX, thereY] = root.getLocationInWindow()

    this._root = root
    this._x = hereX - thereX + x
    this._y = hereY - thereY + y

    this._send(action)
  }

  _send(action) {
    const event = MotionEvent.obtain(
      this._downTime,
      SystemClock.uptimeMillis(),
      action,
      this._x,
      this._y,
      0
    )

    try {
      this._root.dispatchTouchEvent(event)
    } finally {
      event.recycle()
    }
  }
}

// The activity has one content view, so the tests share a root and swap what
// is inside it.
let root = null

exports.root = function shared() {
  if (root === null) {
    root = new FrameGroup()

    Activity.setContentView(root)
  }

  return root
}

exports.mount = async function mount(t, child, width = 400, height = 300) {
  const root = exports.root()

  root.addView(child)
  root.setFrame(child, 0, 0, width, height)

  t.teardown(() => {
    root.removeView(child)
  })

  // Android only lays out new content on its next frame.
  await exports.afterAnimationFrame()

  return root
}

// Placed away from the corner of the root, so a point has to be converted to
// reach the view.
exports.place = function place(t, view, width, height) {
  const group = new FrameGroup()

  group.addView(view)
  group.setFrame(view, 40, 30, width, height)

  return exports.mount(t, group)
}

// The size a view asks for when nothing limits it.
exports.measure = function measure(view) {
  const { makeMeasureSpec, UNSPECIFIED } = View.MeasureSpec

  const spec = makeMeasureSpec(0, UNSPECIFIED)

  view.measure(spec, spec)

  return { width: view.getMeasuredWidth(), height: view.getMeasuredHeight() }
}
