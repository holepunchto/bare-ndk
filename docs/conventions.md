# Conventions

Each API maps to one Android API, under the same name, and does not combine calls or invent names. This document describes how Android's API is translated to JavaScript, and where it diverges.

## Methods

A method keeps its name, and its arguments keep their order. Getters and setters are methods too, so they look as they do in Android. Nothing becomes a JavaScript property.

```js
field.setSelection(0, 5)
drawable.setBounds(0, 0, 100, 100)

view.setAlpha(0.5)
view.getAlpha() // 0.5
toggle.isChecked()
```

A method belongs to the class that declares it, and its subclasses have it too, as in Android. `requestFocus()` is declared by `View`, so every view has it, and `setHint()` is declared by `TextView`, so an `EditText` has it as well.

```js
new Switch().requestFocus()
new EditText().setHint('Name')
```

An argument can be left out only where Android has an overload without it. Android has `setTextSize(size)` next to `setTextSize(unit, size)`, so both work, but every `MotionEvent.obtain()` takes a `metaState`, so it must be given.

```js
label.setTextSize(24)
label.setTextSize(TypedValue.COMPLEX_UNIT_PX, 24)

MotionEvent.obtain(downTime, eventTime, MotionEvent.ACTION_DOWN, x, y, 0)
```

A method that returns nothing in Android returns the object it was called on, so calls can be chained. `MotionEvent.recycle()` is the exception, as the event cannot be used after it.

```js
view.setPadding(0, 0, 0, 0).scrollTo(0, 0)
```

Where Android accepts `null` for an argument, so does the method, such as to clear a value that was set before.

```js
field.setHint('Name')
field.setHint(null)
```

## Events

A callback, either of a listener or a method that a subclass overrides, becomes an event named after the callback without its `on` or `do` prefix. Where Android has both for the same change, the event follows the method a subclass overrides, so a scroll emits `scrollChanged` and not `scrollChange`.

| Callback             | Declared by                              | Event            |
| -------------------- | ---------------------------------------- | ---------------- |
| `onCheckedChanged()` | `CompoundButton.OnCheckedChangeListener` | `checkedChanged` |
| `onScrollChanged()`  | `View`, overridden by a subclass         | `scrollChanged`  |
| `doFrame()`          | `Choreographer.FrameCallback`            | `frame`          |

An event passes every argument of the callback except the object that emits it, as that is the object the listener is on. A method that a subclass overrides has no such argument, so all of its arguments are passed.

```js
// onCheckedChanged(button, checked)
toggle.on('checkedChanged', (checked) => {})

// onScrollChanged(x, y, oldX, oldY)
scroller.on('scrollChanged', (x, y, oldX, oldY) => {})
```

An object with fields, such as a `Rect` or a `Configuration`, is passed as a plain object.

```js
field.on('focusChanged', (focused, direction, previous) => {
  if (focused && previous !== null) previous.left
})

Activity.on('configurationChanged', (configuration) => {
  configuration.uiMode & Configuration.UI_MODE_NIGHT_MASK
})
```

A listener argument of a method is left out, as the listener becomes an event. The event is emitted by the object that the callback receives, which is usually the object the method was called on. A button of a dialog is given to the builder, but `onClick(dialog, which)` receives the dialog, so the dialog emits `click`.

```js
// setPositiveButton(text, listener)
const dialog = new AlertDialog.Builder().setPositiveButton('OK').create()

dialog.on('click', (which) => {
  if (which === DialogInterface.BUTTON_POSITIVE) save()
})
```

## Values

A returned object with fields, such as a `Rect` or a `TypedValue`, becomes a plain object with the same field names.

```js
const { left, top, right, bottom } = drawable.getBounds()
```

An argument that Android fills in is returned instead, or `null` when Android reports that it found nothing. A filled in array is returned as an array.

```js
// resolveAttribute(attribute, outValue, resolveRefs)
const value = Activity.getTheme().resolveAttribute('colorAccent', true)

if (value !== null) value.data

// getLocationInWindow(outLocation)
const [x, y] = view.getLocationInWindow()
```

A `String` becomes a JavaScript string. Any other `CharSequence` keeps its class, which offers `toString()` for the text without its styling: a text view given spans returns a `SpannedString`, and an `EditText` returns the `SpannableStringBuilder` it edits.

```js
label.setText('Hello')
label.getText() // 'Hello'

const text = field.getText()

text.append(', world')
text.toString()
```

## Constants

A constant belongs to the class or interface that declares it, under the same name. A class that only inherits a constant does not offer it, so the buttons of a dialog are `DialogInterface.BUTTON_POSITIVE` and not `AlertDialog.BUTTON_POSITIVE`.

```js
view.setVisibility(View.VISIBLE)
label.setGravity(Gravity.CENTER_HORIZONTAL)
field.setInputType(InputType.TYPE_CLASS_TEXT)
```

A nested class stays nested. `WindowInsets.Type.ime()` is a method, as it is in Android.

```js
const spec = View.MeasureSpec.makeMeasureSpec(100, View.MeasureSpec.EXACTLY)

const { bottom } = insets.getInsets(WindowInsets.Type.ime())
```

## Enums

An enum value becomes its name as a string, so it can be looked up on the enum class by name. The enum class offers its values as those strings, under its own name.

```js
image.setScaleType('CENTER_CROP')
image.setScaleType(ImageView.ScaleType.CENTER_CROP) // The same.

label.setEllipsize(TextUtils.TruncateAt.END)
```

## Resources

A resource or constant from Android's `R`, such as a theme or an attribute, is given by its field name. Where Android takes a resource id, an id that Android returned can be given instead, such as the `resourceId` of a `TypedValue`.

```js
Activity.setTheme('Theme_DeviceDefault_DayNight')

const window = Activity.getWindow()

window.setBackgroundDrawableResource('screen_background_dark')

const { resourceId } = Activity.getTheme().resolveAttribute('windowBackground', true)

window.setBackgroundDrawableResource(resourceId)
```

## Contexts and services

A view or object that Android makes from a `Context` is made from the activity, so constructors take no context.

```js
// new TextView(context)
const label = new TextView()
```

A system service that Android gets from the activity with `getSystemService()`, such as `ClipboardManager` or `UiModeManager`, is an object that already exists, like the activity itself.

```js
ClipboardManager.setPrimaryClip(ClipData.newPlainText('Greeting', 'Hello'))

UiModeManager.setApplicationNightMode(UiModeManager.MODE_NIGHT_YES)
```

## Divergences

Some parts have no Android API to map to:

- `FrameGroup` places each child at an exact frame and reports touches. Android has no view group that does this.
- `LetterSpacingSpan` sets the letter spacing of a range of text. Android has no span that does this.

Android tells only a subclass about some changes, such as focus, so the views this module makes are subclasses that report them. A view that Android made, such as the one `getRootView()` returns once the view is attached, reports no events, and listening for one throws.
