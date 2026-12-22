const { test } = require('bare-tap')
const {
  ColorStateList,
  EditText,
  EditorInfo,
  FrameGroup,
  InputType,
  ProgressBar,
  ScrollView,
  SpannableStringBuilder,
  Switch,
  View
} = require('..')
const { afterAnimationFrame, measure, mount, place, Pointer } = require('./helpers')

test('emits when the text of a field changes', (t) => {
  const field = new EditText()

  const events = []

  field.on('textChanged', (text, ...args) => {
    t.ok(text instanceof SpannableStringBuilder, 'an editable')

    events.push([text.toString(), ...args])
  })

  field.setText('Hello')
  field.setText('Hi')

  t.deepStrictEqual(events, [
    ['Hello', 0, 0, 5],
    ['Hi', 0, 5, 2]
  ])
})

test('edits the text of a field through its editable', (t) => {
  const field = new EditText().setText('Hello')
  const text = field.getText()

  t.ok(text instanceof SpannableStringBuilder, 'an editable')
  t.ok(field.getText() === text, 'the same one')

  text.append(', world')

  t.equal(field.getText().toString(), 'Hello, world', 'edited')
})

test('stops reporting once nothing listens', (t) => {
  const field = new EditText()

  let changes = 0

  const onchanged = () => changes++

  field.on('textChanged', onchanged)
  field.setText('a')
  field.off('textChanged', onchanged)
  field.setText('b')

  t.equal(changes, 1)
})

test('selects text in a field', (t) => {
  const field = new EditText()

  field.setText('Hello')

  const events = []

  field.on('selectionChanged', (start, end) => events.push([start, end]))

  t.ok(field.setSelection(1, 3) === field, 'returns the field')

  t.deepStrictEqual([field.getSelectionStart(), field.getSelectionEnd()], [1, 3], 'selected')

  field.setSelection(2)

  t.deepStrictEqual([field.getSelectionStart(), field.getSelectionEnd()], [2, 2], 'a caret')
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

  const type = InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_EMAIL_ADDRESS

  t.equal(field.getHint(), null, 'no hint')

  field.setHint('Email')
  field.setInputType(type)
  field.setImeOptions(EditorInfo.IME_ACTION_SEND)

  t.equal(field.getHint(), 'Email', 'hint')
  t.equal(field.getInputType(), type, 'input type')
  t.equal(field.getInputType() & InputType.TYPE_MASK_CLASS, InputType.TYPE_CLASS_TEXT, 'class')
  t.equal(field.getImeOptions(), EditorInfo.IME_ACTION_SEND, 'action')

  field.setHint(null)

  t.equal(field.getHint(), null, 'hint cleared')
})

test('sets the hint colour of a field', (t) => {
  const field = new EditText()

  field.setHintTextColor(0xff336699)

  t.equal(field.getCurrentHintTextColor() >>> 0, 0xff336699)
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

  a.on('focusChanged', (...args) => events.push(args))

  t.ok(a.requestFocus(), 'takes the focus')

  await afterAnimationFrame()

  b.requestFocus()

  await afterAnimationFrame()

  t.deepStrictEqual(events, [
    [true, View.FOCUS_DOWN, null],
    [false, 0, null]
  ])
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

  // Outside touch mode, Android hands the focus back to the first view that
  // takes it, so only the loss is checked.
  t.equal(events[0], false, 'lost the focus')
})

test('any view reports its focus', async (t) => {
  // In touch mode, a view that is not made for it refuses the focus.
  const scroller = new ScrollView().setFocusableInTouchMode(true)

  await mount(t, scroller)

  const events = []

  scroller.on('focusChanged', (focused) => events.push(focused))

  t.ok(scroller.requestFocus(), 'takes the focus')

  await afterAnimationFrame()

  t.deepStrictEqual(events, [true])
})

test('focuses a field with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const field = new EditText()

  await place(t, field, 300, 100)

  const events = []

  field.on('focusChanged', (focused) => events.push(focused))

  await pointer.tap(field)

  t.deepStrictEqual(events, [true])
})

test('a switch shows text', (t) => {
  const toggle = new Switch()

  t.ok(toggle.setText('Wi-Fi') === toggle, 'returns the switch')
  t.equal(toggle.getText(), 'Wi-Fi')
})

test('emits when a switch is toggled', (t) => {
  const toggle = new Switch()

  let changes = 0

  toggle.on('checkedChanged', () => changes++)

  t.equal(toggle.isChecked(), false, 'off')

  toggle.setChecked(true)

  t.equal(toggle.isChecked(), true, 'on')
  t.equal(changes, 1, 'emitted for a change from code')

  toggle.setChecked(true)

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
  t.equal(toggle.isChecked(), true, 'on')
})

test('measures a switch', (t) => {
  const { width, height } = measure(new Switch())

  t.ok(width > 0 && height > 0)
})

test('takes the drawables of another switch', (t) => {
  const toggle = new Switch()
  const other = new Switch()

  t.ok(toggle.getThumbDrawable() !== other.getThumbDrawable(), 'its own')

  toggle.setThumbDrawable(other.getThumbDrawable())
  toggle.setTrackDrawable(other.getTrackDrawable())

  t.ok(toggle.getThumbDrawable() === other.getThumbDrawable(), 'the thumb')
  t.ok(toggle.getTrackDrawable() === other.getTrackDrawable(), 'the track')
})

test('tints a switch and clears the tint', (t) => {
  const toggle = new Switch()

  toggle.setThumbTintList(ColorStateList.valueOf(0xffff0000))

  t.equal(toggle.getThumbTintList().getDefaultColor(), 0xffff0000 | 0, 'tinted')

  toggle.setThumbTintList(null)

  t.equal(toggle.getThumbTintList(), null, 'cleared')
})

test('disables a switch', (t) => {
  const toggle = new Switch()

  toggle.setEnabled(false)

  t.equal(toggle.isEnabled(), false)
})

test('does not toggle a disabled switch with the pointer', async (t) => {
  const pointer = new Pointer()

  t.teardown(() => pointer.destroy())

  const toggle = new Switch()
  const { width, height } = measure(toggle)

  toggle.setEnabled(false)

  await place(t, toggle, width, height)

  let changes = 0

  toggle.on('checkedChanged', () => changes++)

  await pointer.tap(toggle)

  t.equal(changes, 0, 'not changed')
  t.equal(toggle.isChecked(), false, 'off')
})

test('spins a progress bar', (t) => {
  const bar = new ProgressBar()

  bar.setIndeterminate(true)

  t.equal(bar.isIndeterminate(), true, 'spinning')

  bar.setIndeterminateTintList(ColorStateList.valueOf(0xffff0000))

  t.equal(bar.getIndeterminateTintList().getDefaultColor(), 0xffff0000 | 0, 'tinted')

  bar.setIndeterminateTintList(null)

  t.equal(bar.getIndeterminateTintList(), null, 'cleared')
})

test('moves a drawable', (t) => {
  const drawable = new ProgressBar().getIndeterminateDrawable()

  drawable.setBounds(1, 2, 30, 40)

  t.deepStrictEqual(drawable.getBounds(), { left: 1, top: 2, right: 30, bottom: 40 })
})
