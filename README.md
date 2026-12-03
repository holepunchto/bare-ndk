# bare-ndk

Android views for Bare. It gives you Android's own views in JavaScript, along with a runtime that starts the activity for you, so a Bare app can have a native Android screen.

```
npm i bare-ndk
```

## Usage

```js
const { Activity, FrameGroup, Gravity, TextView } = require('bare-ndk')

const root = new FrameGroup()

const label = new TextView()

label.setText('Hello')
label.setTextSize(24)
label.setGravity(Gravity.CENTER_HORIZONTAL | Gravity.CENTER_VERTICAL)

root.addView(label)

// A frame group places each child at an exact frame, so the label follows the screen.
root.on('sizeChanged', (width, height) => {
  root.setFrame(label, 0, 0, width, height)
})

Activity.setContentView(root)
```

Build the app with `bare-build` and this runtime:

```console
bare-build --host android-arm64 --runtime bare-ndk/runtime --identifier com.example.hello index.js
```

Lengths are in physical pixels, unless Android's own method takes another unit, as `setTextSize()` does. Colours are ARGB numbers, such as `0xff0000ff` for blue. Objects that have events, such as frame groups, `EditText` and `Switch`, emit them as ordinary events. Android is only asked to report an event while something listens to it.

## Conventions

How Android's API is translated to JavaScript, and where it diverges, is described in [`docs/conventions.md`](docs/conventions.md).

## License

Apache-2.0
