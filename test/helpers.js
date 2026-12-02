const { afterAnimationFrame } = require('bare-animation-frame')
const { Activity, FrameGroup, View } = require('..')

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
  await afterAnimationFrame()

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

  return { width: view.measuredWidth, height: view.measuredHeight }
}
