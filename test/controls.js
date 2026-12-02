const { test } = require('bare-tap')
const { afterAnimationFrame } = require('bare-animation-frame')
const Pointer = require('bare-pointer')
const { ColorStateList, EditText, FrameGroup, ProgressBar, Switch } = require('..')
const { measure, mount, place } = require('./helpers')

test('emits when the text of a field changes', (t) => {
  const field = new EditText()

  const events = []

  field.on('textChanged', (...args) => events.push(args))

  field.text = 'Hello'
  field.text = 'Hi'

  t.deepStrictEqual(events, [
    ['Hello', 0, 0, 5],
    ['Hi', 0, 5, 2]
  ])
})

test('stops reporting once nothing listens', (t) => {
  const field = new EditText()

  let changes = 0

  const onchanged = () => changes++

  field.on('textChanged', onchanged)
  field.text = 'a'
  field.off('textChanged', onchanged)
  field.text = 'b'

  t.equal(changes, 1)
})

test('selects text in a field', (t) => {
  const field = new EditText()

  field.text = 'Hello'

  const events = []

  field.on('selectionChanged', (start, end) => events.push([start, end]))

  t.ok(field.setSelection(1, 3) === field, 'returns the field')

  t.deepStrictEqual([field.selectionStart, field.selectionEnd], [1, 3], 'selected')

  field.setSelection(2)

  t.deepStrictEqual([field.selectionStart, field.selectionEnd], [2, 2], 'a caret')
  t.deepStrictEqual(
    events,
    [
      [1, 3],
      [2, 2]
    ],
    'emitted'
  )
})

test('sets the hints of a field', (t) => {
  const field = new EditText()
  const { INPUT_TYPE, IME_OPTIONS } = EditText

  const type = INPUT_TYPE.CLASS_TEXT | INPUT_TYPE.TEXT_VARIATION_EMAIL_ADDRESS

  t.equal(field.hint, null, 'no hint')

  field.hint = 'Email'
  field.inputType = type
  field.imeOptions = IME_OPTIONS.ACTION_SEND

  t.equal(field.hint, 'Email', 'hint')
  t.equal(field.inputType, type, 'input type')
  t.equal(field.inputType & INPUT_TYPE.MASK_CLASS, INPUT_TYPE.CLASS_TEXT, 'class')
  t.equal(field.imeOptions, IME_OPTIONS.ACTION_SEND, 'action')
})

test('sets the hint colour of a field', (t) => {
  const field = new EditText()

  field.hintTextColor = 0xff336699

  t.equal(field.hintTextColor >>> 0, 0xff336699)
})

test('reports focus moving between fields', async (t) => {
  const group = new FrameGroup()
  const a = new EditText()
  const b = new EditText()

  group.addView(a)
  group.addView(b)
  group.setFrame(a, 0, 0, 400, 100)
  group.setFrame(b, 0, 100, 400, 100)

  await mount(t, group)

  const events = []

  a.on('focusChanged', (focused) => events.push(focused))

  a.requestFocus()

  await afterAnimationFrame()

  b.requestFocus()

  await afterAnimationFrame()

  t.deepStrictEqual(events, [1, 0])
})

test('gives up the focus', async (t) => {
  const field = new EditText()

  await mount(t, field)

  field.requestFocus()

  await afterAnimationFrame()

  const events = []

  field.on('focusChanged', (focused) => events.push(focused))

  t.ok(field.clearFocus() === field, 'returns the field')

  await afterAnimationFrame()

  t.deepStrictEqual(events, [0], 'lost the focus')
})

test('focuses a field with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const field = new EditText()

  await place(t, field, 300, 100)

  const events = []

  field.on('focusChanged', (focused) => events.push(focused))

  await pointer.tap(field)

  t.deepStrictEqual(events, [1])
})

test('emits when a switch is toggled', (t) => {
  const toggle = new Switch()

  let changes = 0

  toggle.on('checkedChanged', () => changes++)

  t.equal(toggle.checked, false, 'off')

  toggle.checked = true

  t.equal(toggle.checked, true, 'on')
  t.equal(changes, 1, 'emitted for a change from code')

  toggle.checked = true

  t.equal(changes, 1, 'not for the same value')
})

test('toggles a switch with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const toggle = new Switch()
  const { width, height } = measure(toggle)

  await place(t, toggle, width, height)

  let changes = 0

  toggle.on('checkedChanged', () => changes++)

  await pointer.tap(toggle)

  t.equal(changes, 1, 'changed')
  t.equal(toggle.checked, true, 'on')
})

test('measures a switch', (t) => {
  const { width, height } = measure(new Switch())

  t.ok(width > 0 && height > 0)
})

test('takes the drawables of another switch', (t) => {
  const toggle = new Switch()
  const other = new Switch()

  t.ok(toggle.thumbDrawable !== other.thumbDrawable, 'its own')

  toggle.thumbDrawable = other.thumbDrawable
  toggle.trackDrawable = other.trackDrawable

  t.ok(toggle.thumbDrawable === other.thumbDrawable, 'the thumb')
  t.ok(toggle.trackDrawable === other.trackDrawable, 'the track')
})

test('tints a switch and clears the tint', (t) => {
  const toggle = new Switch()

  toggle.thumbTintList = ColorStateList.valueOf(0xffff0000)

  t.equal(toggle.thumbTintList.defaultColor, 0xffff0000 | 0, 'tinted')

  toggle.thumbTintList = null

  t.equal(toggle.thumbTintList, null, 'cleared')
})

test('disables a switch', (t) => {
  const toggle = new Switch()

  toggle.enabled = false

  t.equal(toggle.enabled, false)
})

test('does not toggle a disabled switch with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const toggle = new Switch()
  const { width, height } = measure(toggle)

  toggle.enabled = false

  await place(t, toggle, width, height)

  let changes = 0

  toggle.on('checkedChanged', () => changes++)

  await pointer.tap(toggle)

  t.equal(changes, 0, 'not changed')
  t.equal(toggle.checked, false, 'off')
})

test('spins a progress bar', (t) => {
  const bar = new ProgressBar()

  bar.indeterminate = true

  t.equal(bar.indeterminate, true, 'spinning')

  bar.indeterminateTintList = ColorStateList.valueOf(0xffff0000)

  t.equal(bar.indeterminateTintList.defaultColor, 0xffff0000 | 0, 'tinted')

  bar.indeterminateTintList = null

  t.equal(bar.indeterminateTintList, null, 'cleared')
})

test('moves a drawable', (t) => {
  const drawable = new ProgressBar().indeterminateDrawable

  drawable.setBounds(1, 2, 30, 40)

  t.deepStrictEqual(drawable.bounds, { left: 1, top: 2, right: 30, bottom: 40 })
})
