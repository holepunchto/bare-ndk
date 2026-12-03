const { test } = require('bare-tap')
const {
  AlertDialog,
  BitmapFactory,
  ColorStateList,
  Choreographer,
  ClipData,
  ClipboardManager,
  FrameCallback,
  ImageView,
  TextView,
  WebView
} = require('..')
const { afterAnimationFrame, mount } = require('./helpers')

const fixture = require.asset('./fixtures/image.png', __filename)

test('calls a frame callback once per post', async (t) => {
  const choreographer = Choreographer.getInstance()
  const callback = new FrameCallback()

  t.ok(Choreographer.getInstance() === choreographer, 'same choreographer wrapper')

  const times = []

  await new Promise((resolve) => {
    callback.on('frame', (time) => {
      times.push(time)

      if (times.length === 2) resolve()
      else choreographer.postFrameCallback(callback)
    })

    choreographer.postFrameCallback(callback)
  })

  t.ok(times[1] > times[0])
})

test('takes back a frame callback', async (t) => {
  const choreographer = Choreographer.getInstance()
  const removed = new FrameCallback()
  const kept = new FrameCallback()

  let called = false

  removed.on('frame', () => {
    called = true
  })

  const frame = new Promise((resolve) => kept.on('frame', resolve))

  choreographer.postFrameCallback(removed).postFrameCallback(kept)
  choreographer.removeFrameCallback(removed)

  await frame

  t.notOk(called)
})

test('puts text on the clipboard', (t) => {
  const clip = ClipData.newPlainText('Test', 'Grüße 👋')

  t.ok(ClipboardManager.setPrimaryClip(clip) === ClipboardManager, 'returns the manager')

  t.ok(ClipboardManager.hasPrimaryClip(), 'has a clip')

  const primary = ClipboardManager.getPrimaryClip()

  t.equal(primary.getItemCount(), 1, 'one item')
  t.equal(primary.getItemAt(0).coerceToText(), 'Grüße 👋', 'the text')

  const unlabelled = ClipData.newPlainText(null, 'Hello')

  t.equal(unlabelled.getItemAt(0).coerceToText(), 'Hello', 'without a label')

  t.ok(ClipboardManager.clearPrimaryClip() === ClipboardManager, 'returns the manager')

  t.notOk(ClipboardManager.hasPrimaryClip(), 'cleared')
})

test('decodes an image file', (t) => {
  const bitmap = BitmapFactory.decodeFile(fixture)

  t.equal(bitmap.getWidth(), 40, 'width')
  t.equal(bitmap.getHeight(), 20, 'height')

  bitmap.setDensity(320)

  t.equal(bitmap.getDensity(), 320, 'density')
  t.equal(BitmapFactory.decodeFile('/missing.png'), null, 'a missing file')
})

test('shows a bitmap', async (t) => {
  const view = new ImageView()

  t.equal(view.getScaleType(), ImageView.ScaleType.FIT_CENTER, 'fits by default')

  view.setScaleType(ImageView.ScaleType.CENTER_CROP)
  view.setImageTintList(ColorStateList.valueOf(0xffff0000))

  t.equal(view.getImageTintList().getDefaultColor(), 0xffff0000 | 0, 'tinted')

  view.setImageTintList(null)

  t.equal(view.getImageTintList(), null, 'tint cleared')

  view.setImageBitmap(BitmapFactory.decodeFile(fixture))

  await mount(t, view)

  t.equal(view.getScaleType(), ImageView.ScaleType.CENTER_CROP, 'scale type')

  t.ok(view.setImageBitmap(null) === view, 'cleared')
})

test('sets the settings of a web view', (t) => {
  const view = new WebView()
  const settings = view.getSettings()

  t.ok(view.getSettings() === settings, 'same settings wrapper')
  const agent = settings.getUserAgentString()

  t.ok(agent.length > 0, 'a user agent')

  settings.setJavaScriptEnabled(true)
  settings.setDomStorageEnabled(true)
  settings.setUserAgentString('Test')

  t.equal(settings.getJavaScriptEnabled(), true, 'JavaScript')
  t.equal(settings.getDomStorageEnabled(), true, 'DOM storage')
  t.equal(settings.getUserAgentString(), 'Test', 'user agent')

  settings.setUserAgentString(null)

  t.equal(settings.getUserAgentString(), agent, 'back to the default user agent')
})

test('loads a page into a web view', async (t) => {
  const view = new WebView()

  t.ok(WebView.setWebContentsDebuggingEnabled(true) === WebView, 'returns the class')

  view.loadData('<p>Hello</p>', 'text/html', 'utf-8')
  view.loadDataWithBaseURL('https://example.com/', '<p>Hello</p>', null, null, null)
  view.loadUrl('about:blank')

  await mount(t, view)

  t.equal(view.getWidth(), 400)
})

test('shows and cancels a dialog', async (t) => {
  const dialog = new AlertDialog.Builder()
    .setTitle('Title')
    .setMessage('Message')
    .setPositiveButton('OK')
    .setNegativeButton('Cancel')
    .create()

  const cancelled = new Promise((resolve) => dialog.once('cancel', resolve))

  t.ok(dialog.show() === dialog, 'returns the dialog')

  await afterAnimationFrame()

  t.ok(dialog.cancel() === dialog, 'returns the dialog')

  await cancelled

  t.pass('cancelled')
})

test('dismisses a dialog without cancelling it', async (t) => {
  const dialog = new AlertDialog.Builder()
    .setTitle(null)
    .setMessage(null)
    .setPositiveButton('OK')
    .create()

  let cancels = 0

  dialog.on('cancel', () => cancels++)

  dialog.show()

  await afterAnimationFrame()

  t.ok(dialog.dismiss() === dialog, 'returns the dialog')

  await afterAnimationFrame()

  t.equal(cancels, 0, 'not cancelled')
})

test('rejects a constant name that Android does not have', (t) => {
  t.throws(() => new ImageView().setScaleType('NONEXISTENT'), TypeError)
  t.throws(() => new TextView().setEllipsize('NONEXISTENT'), TypeError)
})

test('rejects a constant name with a NUL', (t) => {
  t.throws(() => {
    new ImageView().setScaleType('CENTER\0_CROP')
  }, TypeError)
  t.throws(() => {
    new TextView().setEllipsize('END\0')
  }, TypeError)
})
