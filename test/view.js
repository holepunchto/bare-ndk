const { test } = require('bare-tap')
const { FrameGroup, GradientDrawable, View } = require('..')
const { afterAnimationFrame, mount, place, Pointer } = require('./helpers')

test('cannot construct a plain view', (t) => {
  t.throws(() => new View(), TypeError)
})

test('has no size until laid out', async (t) => {
  const group = new FrameGroup()

  t.equal(group.getWidth(), 0, 'no width')
  t.equal(group.getHeight(), 0, 'no height')

  await mount(t, group, 200, 100)

  t.equal(group.getWidth(), 200, 'width')
  t.equal(group.getHeight(), 100, 'height')
})

test('places a child at an exact frame', async (t) => {
  const group = new FrameGroup()
  const child = new FrameGroup()

  group.addView(child)
  group.setFrame(child, 30, 40, 50, 60)

  await mount(t, group)

  const [outerX, outerY] = group.getLocationInWindow()
  const [innerX, innerY] = child.getLocationInWindow()

  t.deepStrictEqual(
    [innerX - outerX, innerY - outerY, child.getWidth(), child.getHeight()],
    [30, 40, 50, 60]
  )
})

test('finds the root of its hierarchy', async (t) => {
  const group = new FrameGroup()
  const child = new FrameGroup()

  group.addView(child)

  t.ok(child.getRootView() === group, 'the topmost group before attaching')

  await mount(t, group)

  const root = child.getRootView()

  t.ok(root !== group, 'the window once attached')
  t.ok(group.getRootView() === root, 'the same for every view in it')
  t.ok(
    root.getWidth() >= group.getWidth() && root.getHeight() >= group.getHeight(),
    'around the group'
  )
})

test('a view that Android made reports no events', async (t) => {
  const group = new FrameGroup()

  await mount(t, group)

  const root = group.getRootView()

  t.throws(() => root.on('focusChanged', () => {}), /not made by bare-ndk/)
})

test('emits when the size of a group changes', async (t) => {
  const group = new FrameGroup()

  const sizes = []

  group.on('sizeChanged', (...args) => sizes.push(args))

  const root = await mount(t, group, 200, 100)

  root.setFrame(group, 0, 0, 300, 150)

  await afterAnimationFrame()

  t.deepStrictEqual(sizes, [
    [200, 100, 0, 0],
    [300, 150, 200, 100]
  ])
})

test('adds a child at an index', async (t) => {
  const group = new FrameGroup()
  const a = new FrameGroup()
  const b = new FrameGroup()

  t.ok(group.addView(a) === group, 'returns the group')

  group.addView(b, 0)
  group.setFrame(a, 0, 0, 10, 10)
  group.setFrame(b, 0, 0, 20, 20)

  await mount(t, group)

  t.equal(a.getWidth(), 10, 'first')
  t.equal(b.getWidth(), 20, 'second')

  t.ok(group.removeView(a) === group, 'returns the group')
})

test('scrolls the content of a view', async (t) => {
  const group = new FrameGroup()

  await mount(t, group)

  t.ok(group.scrollTo(10, 20) === group, 'returns the view')
  t.equal(group.getScrollX(), 10, 'x')
  t.equal(group.getScrollY(), 20, 'y')
})

test('disables a view', (t) => {
  const group = new FrameGroup()

  t.equal(group.isEnabled(), true, 'enabled')

  group.setEnabled(false)

  t.equal(group.isEnabled(), false, 'disabled')
})

test('sets the look of a view', (t) => {
  const group = new FrameGroup()

  t.equal(group.getBackground(), null, 'no background')
  t.equal(group.getVisibility(), View.VISIBLE, 'visible')
  t.equal(group.getAlpha(), 1, 'opaque')

  group
    .setAlpha(0.5)
    .setVisibility(View.GONE)
    .setElevation(4)
    .setOutlineAmbientShadowColor(0xff102030)
    .setOutlineSpotShadowColor(0xff405060)
    .setClipToOutline(true)
    .setClipChildren(false)
    .setDefaultFocusHighlightEnabled(false)

  t.equal(group.getAlpha(), 0.5, 'alpha')
  t.equal(group.getVisibility(), View.GONE, 'gone')
  t.equal(group.getElevation(), 4, 'elevation')
  t.equal(group.getOutlineAmbientShadowColor() >>> 0, 0xff102030, 'ambient shadow')
  t.equal(group.getOutlineSpotShadowColor() >>> 0, 0xff405060, 'spot shadow')
  t.equal(group.getClipToOutline(), true, 'clipped to the outline')
  t.equal(group.getClipChildren(), false, 'children not clipped')
  t.equal(group.getDefaultFocusHighlightEnabled(), false, 'no focus highlight')
})

test('keeps the background wrapper', (t) => {
  const group = new FrameGroup()
  const background = new GradientDrawable()

  background.setColor(0xff0000ff).setCornerRadius(4).setStroke(1, 0xff000000, 2, 2)
  background.setCornerRadii([1, 1, 2, 2, 3, 3, 4, 4])

  group.setBackground(background)

  t.ok(group.getBackground() === background, 'same wrapper')

  group.setBackground(null)

  t.equal(group.getBackground(), null, 'cleared')
})

test('transforms a view', (t) => {
  const group = new FrameGroup()

  group
    .setTranslationX(1)
    .setTranslationY(2)
    .setTranslationZ(3)
    .setScaleX(2)
    .setScaleY(0.5)
    .setRotation(45)
    .setRotationX(10)
    .setRotationY(20)
    .setPivotX(5)
    .setPivotY(6)
    .setCameraDistance(1000)

  t.deepStrictEqual(
    {
      translationX: group.getTranslationX(),
      translationY: group.getTranslationY(),
      translationZ: group.getTranslationZ(),
      scaleX: group.getScaleX(),
      scaleY: group.getScaleY(),
      rotation: group.getRotation(),
      rotationX: group.getRotationX(),
      rotationY: group.getRotationY(),
      pivotX: group.getPivotX(),
      pivotY: group.getPivotY()
    },
    {
      translationX: 1,
      translationY: 2,
      translationZ: 3,
      scaleX: 2,
      scaleY: 0.5,
      rotation: 45,
      rotationX: 10,
      rotationY: 20,
      pivotX: 5,
      pivotY: 6
    },
    'each part'
  )

  // Android keeps the distance divided by the density of the display.
  t.equal(Math.round(group.getCameraDistance()), 1000, 'camera distance')
})

test('pads a view', (t) => {
  const group = new FrameGroup()

  t.ok(group.setPadding(1, 2, 3, 4) === group, 'returns the view')

  t.equal(group.getBackground(), null, 'no background')
  t.ok(group.setBackgroundColor(0x80ff0000) === group, 'returns the view')
  t.ok(group.getBackground() !== null, 'a background')
})

test('touches a view with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const view = new FrameGroup()

  await place(t, view, 200, 150)

  const events = []

  for (const name of ['down', 'move', 'up']) {
    view.on(name, (x, y) => events.push([name, x, y]))
  }

  await pointer.down(view, 10, 10)
  await pointer.move(view, 50, 40)
  await pointer.move(view, 90, 70)
  await pointer.up()

  t.deepStrictEqual(events, [
    ['down', 10, 10],
    ['move', 50, 40],
    ['move', 90, 70],
    ['up', 90, 70]
  ])
})
