const fs = require('bare-fs')
const { test } = require('bare-tap')
const {
  Activity,
  Configuration,
  DisplayMetrics,
  EditText,
  FrameGroup,
  UiModeManager,
  WindowInsets
} = require('..')
const { afterAnimationFrame, mount, root } = require('./helpers')

// Insets arrive several times as the keyboard animates, so this waits for the
// one that settles the question.
function insets(group, settled) {
  return new Promise((resolve) => {
    const onchange = (windowInsets) => {
      const keyboard = windowInsets.getInsets(WindowInsets.Type.ime()).bottom

      if (!settled(keyboard)) return

      group.off('applyWindowInsets', onchange)
      resolve(keyboard)
    }

    group.on('applyWindowInsets', onchange)
  })
}

test('reads and writes in the files directory', (t) => {
  const path = Activity.getFilesDir().getAbsolutePath()
  const file = path + '/bare-ndk-files-' + Date.now()

  t.teardown(() => fs.rmSync(file, { force: true }))

  fs.writeFileSync(file, 'hello')

  t.equal(fs.readFileSync(file, 'utf8'), 'hello')
})

test('reads the display metrics', (t) => {
  const { density, densityDpi, widthPixels, heightPixels } =
    Activity.getResources().getDisplayMetrics()

  t.ok(density > 0, 'a density')
  t.equal(density * DisplayMetrics.DENSITY_DEFAULT, densityDpi, 'counted against the default')
  t.ok(widthPixels > 0 && heightPixels > 0, 'a size')
})

test('reads the configuration', (t) => {
  const configuration = Activity.getResources().getConfiguration()
  const { UI_MODE_NIGHT_MASK: MASK, UI_MODE_NIGHT_NO: NO, UI_MODE_NIGHT_YES: YES } = Configuration

  t.ok(configuration.fontScale > 0, 'a font scale')
  t.ok(configuration.screenWidthDp > 0, 'a width')
  t.ok([NO, YES].includes(configuration.uiMode & MASK), 'light or dark')
})

test('keeps the resources wrapper', (t) => {
  t.ok(Activity.getResources() === Activity.getResources())
})

test('reads a colour from the theme', (t) => {
  const { data } = Activity.getTheme().resolveAttribute('colorBackground', true)

  t.equal(data >>> 24, 0xff)
})

test('sets the window background by name or by id', (t) => {
  const window = Activity.getWindow()
  const theme = Activity.getTheme()

  t.ok(window.setBackgroundDrawableResource('screen_background_dark') === window, 'by name')

  const { resourceId } = theme.resolveAttribute('windowBackground', true)

  t.ok(window.setBackgroundDrawableResource(resourceId) === window, 'by id')
})

test('rejects a resource name with a NUL', (t) => {
  t.throws(() => Activity.setTheme('Theme_DeviceDefault\0_DayNight'), TypeError)
  t.throws(() => Activity.getTheme().resolveAttribute('colorAccent\0', true), TypeError)
  t.throws(
    () => Activity.getWindow().setBackgroundDrawableResource('screen_background_dark\0'),
    TypeError
  )
})

test('rejects a resource name that Android does not have', (t) => {
  t.throws(() => Activity.setTheme('Theme_Nonexistent'), TypeError)
  t.throws(() => Activity.getTheme().resolveAttribute('nonexistent', true), TypeError)
  t.throws(() => Activity.getWindow().setBackgroundDrawableResource('nonexistent'), TypeError)
})

test('applies a theme by id', (t) => {
  const { resourceId } = Activity.getTheme().resolveAttribute('alertDialogTheme', true)

  t.teardown(() => Activity.setTheme('Theme_DeviceDefault_Light_DarkActionBar'))

  t.ok(Activity.setTheme(resourceId) === Activity, 'returns the activity')
})

test('reports the insets once attached', async (t) => {
  const group = new FrameGroup()

  t.equal(group.getRootWindowInsets(), null, 'none before')
  t.equal(group.getWindowInsetsController(), null, 'no controller before')

  await mount(t, group)

  const insets = group.getRootWindowInsets()

  t.ok(insets instanceof WindowInsets, 'insets')
  t.ok(group.getWindowInsetsController() !== null, 'a controller')

  const { left, top, right, bottom } = insets.getInsets(WindowInsets.Type.systemBars())

  t.ok(
    [left, top, right, bottom].every((inset) => inset >= 0),
    'system bars'
  )
})

test('shows and hides the keyboard', async (t) => {
  const field = new EditText()
  const group = await mount(t, field)
  const controller = field.getWindowInsetsController()
  const IME = WindowInsets.Type.ime()

  t.teardown(() => {
    controller.hide(IME)
  })

  field.requestFocus()

  await afterAnimationFrame()

  let shown = insets(group, (keyboard) => keyboard > 0)

  t.ok(controller.show(IME) === controller, 'returns the controller')
  t.ok((await shown) > 0, 'shown')

  const hidden = insets(group, (keyboard) => keyboard === 0)

  controller.hide(IME)

  t.equal(await hidden, 0, 'hidden')

  shown = insets(group, (keyboard) => keyboard > 0)

  controller.show(IME)

  t.ok((await shown) > 0, 'shown again')
})

test('switches between light and dark mode', async (t) => {
  const group = root()
  const { UI_MODE_NIGHT_MASK: MASK, UI_MODE_NIGHT_YES: YES, UI_MODE_NIGHT_NO: NO } = Configuration

  const night = () => Activity.getResources().getConfiguration().uiMode & MASK
  const changed = () => new Promise((resolve) => group.once('configurationChanged', resolve))

  const original = night()
  const dark = original !== YES

  let change = changed()

  UiModeManager.setApplicationNightMode(
    dark ? UiModeManager.MODE_NIGHT_YES : UiModeManager.MODE_NIGHT_NO
  )

  const configuration = await change

  t.equal(night(), dark ? YES : NO, 'switched')
  t.equal(configuration.uiMode & MASK, dark ? YES : NO, 'passes the new configuration')

  // Android keeps the mode of an app across launches, so the run leaves it
  // following the system again.
  change = changed()

  UiModeManager.setApplicationNightMode(UiModeManager.MODE_NIGHT_AUTO)

  await change

  t.equal(night(), original, 'follows the system')
})

test('applies a theme and rebases it after a night mode change', async (t) => {
  const { UI_MODE_NIGHT_MASK: MASK, UI_MODE_NIGHT_YES: YES } = Configuration

  const background = () => Activity.getTheme().resolveAttribute('colorBackground', true).data
  const changed = () => new Promise((resolve) => Activity.once('configurationChanged', resolve))

  t.teardown(() => Activity.setTheme('Theme_DeviceDefault_Light_DarkActionBar'))

  Activity.setTheme('Theme_DeviceDefault_Light')

  const light = background()

  t.ok(Activity.setTheme('Theme_DeviceDefault') === Activity, 'returns the activity')
  t.notEqual(background(), light, 'a dark theme')

  Activity.setTheme('Theme_DeviceDefault_DayNight')

  const before = background()
  const dark = (Activity.getResources().getConfiguration().uiMode & MASK) !== YES

  let change = changed()

  UiModeManager.setApplicationNightMode(
    dark ? UiModeManager.MODE_NIGHT_YES : UiModeManager.MODE_NIGHT_NO
  )

  await change

  Activity.getTheme().rebase()

  t.notEqual(background(), before, 'follows the night mode')

  change = changed()

  UiModeManager.setApplicationNightMode(UiModeManager.MODE_NIGHT_AUTO)

  await change
})

test('the activity reports a night mode change without a view', async (t) => {
  const { UI_MODE_NIGHT_MASK: MASK, UI_MODE_NIGHT_YES: YES, UI_MODE_NIGHT_NO: NO } = Configuration

  const night = () => Activity.getResources().getConfiguration().uiMode & MASK
  const changed = () => new Promise((resolve) => Activity.once('configurationChanged', resolve))

  const original = night()
  const dark = original !== YES

  let change = changed()

  UiModeManager.setApplicationNightMode(
    dark ? UiModeManager.MODE_NIGHT_YES : UiModeManager.MODE_NIGHT_NO
  )

  const configuration = await change

  t.equal(night(), dark ? YES : NO, 'switched')
  t.equal(configuration.uiMode & MASK, dark ? YES : NO, 'passes the new configuration')

  change = changed()

  UiModeManager.setApplicationNightMode(UiModeManager.MODE_NIGHT_AUTO)

  await change

  t.equal(night(), original, 'follows the system')
})

test('a timer set from a Java callback fires on time', async (t) => {
  const { UI_MODE_NIGHT_MASK: MASK, UI_MODE_NIGHT_YES: YES } = Configuration

  const dark = (Activity.getResources().getConfiguration().uiMode & MASK) !== YES

  // The event arrives from the looper, outside of the loop of the runtime.
  const change = new Promise((resolve) => Activity.once('configurationChanged', resolve))

  UiModeManager.setApplicationNightMode(
    dark ? UiModeManager.MODE_NIGHT_YES : UiModeManager.MODE_NIGHT_NO
  )

  await change

  const start = Date.now()

  await new Promise((resolve) => setTimeout(resolve, 100))

  const elapsed = Date.now() - start

  const restored = new Promise((resolve) => Activity.once('configurationChanged', resolve))

  UiModeManager.setApplicationNightMode(UiModeManager.MODE_NIGHT_AUTO)

  await restored

  t.ok(elapsed < 1000, `fired after ${elapsed} ms`)
})

test('only web links can start a browsing activity', (t) => {
  t.equal(Activity.openURL('file:///tmp/example'), false)
  t.equal(Activity.openURL('javascript:void(0)'), false)
  t.equal(Activity.openURL('https:///'), false)
  t.throws(() => Activity.openURL('https://example.org/\0'), /null bytes/)
})
