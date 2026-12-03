const { test } = require('bare-tap')
const {
  AbsoluteSizeSpan,
  Activity,
  ForegroundColorSpan,
  FrameGroup,
  Gravity,
  Layout,
  LetterSpacingSpan,
  SpannableStringBuilder,
  Spanned,
  SpannedString,
  TextUtils,
  StrikethroughSpan,
  TextView,
  TypedValue,
  Typeface,
  TypefaceSpan,
  UnderlineSpan,
  View
} = require('..')

test('sets the text of a text view', (t) => {
  const view = new TextView()

  t.equal(view.getText(), '', 'empty')

  view.setText('Grüße 👋')

  t.equal(view.getText(), 'Grüße 👋', 'round trips non-ASCII text')

  view.setText(null)

  t.equal(view.getText(), '', 'cleared')

  view.setText('Hello').setText('')

  t.equal(view.getText(), '', 'emptied')
})

test('sets the size and colour of the text', (t) => {
  const view = new TextView()

  t.ok(view.getTextSize() > 0, 'has a default size')

  t.ok(view.setTextColor(0xff102030) === view, 'returns the view')
  t.equal(view.getCurrentTextColor() >>> 0, 0xff102030, 'colour')

  t.ok(view.setTextSize(TypedValue.COMPLEX_UNIT_PX, 30) === view, 'returns the view')
  t.equal(view.getTextSize(), 30, 'in pixels')

  const { density } = Activity.getResources().getDisplayMetrics()

  view.setTextSize(TypedValue.COMPLEX_UNIT_DIP, 10)

  t.equal(view.getTextSize(), 10 * density, 'in density independent pixels')

  const scaled = new TextView().setTextSize(TypedValue.COMPLEX_UNIT_SP, 10)

  t.ok(view.setTextSize(10) === view, 'returns the view')
  t.equal(view.getTextSize(), scaled.getTextSize(), 'in scaled pixels by default')
})

test('sets how a text view lays out its text', (t) => {
  const view = new TextView()

  t.equal(view.getEllipsize(), null, 'not ellipsized')

  view.setGravity(Gravity.CENTER_HORIZONTAL | Gravity.BOTTOM)
  view.setJustificationMode(Layout.JUSTIFICATION_MODE_INTER_WORD)
  view.setMaxLines(2)
  view.setEllipsize(TextUtils.TruncateAt.END)

  t.equal(view.getGravity(), Gravity.CENTER_HORIZONTAL | Gravity.BOTTOM, 'gravity')
  t.equal(view.getJustificationMode(), Layout.JUSTIFICATION_MODE_INTER_WORD, 'justification')
  t.equal(view.getMaxLines(), 2, 'lines')
  t.equal(view.getEllipsize(), TextUtils.TruncateAt.END, 'ellipsized')

  view.setEllipsize(null)

  t.equal(view.getEllipsize(), null, 'no longer ellipsized')
})

test('spaces the lines of a text view', (t) => {
  const view = new TextView()

  view.setLineSpacing(2, 1.5)

  t.equal(view.getLineSpacingExtra(), 2, 'extra')
  t.equal(view.getLineSpacingMultiplier(), 1.5, 'multiplier')

  view.setLineHeight(40)

  t.equal(view.getLineHeight(), 40, 'line height')
})

test('keeps the typeface wrapper', (t) => {
  const view = new TextView()
  const typeface = Typeface.create('monospace', Typeface.BOLD)

  t.ok(typeface !== null, 'created')

  view.setTypeface(typeface)

  t.ok(view.getTypeface() === typeface, 'same wrapper')

  view.setTypeface(null)

  t.ok(view.getTypeface() !== typeface, 'back to the default')
})

test('derives a typeface from another', (t) => {
  const view = measuring().setText('Hello')
  const base = Typeface.create('sans-serif', Typeface.NORMAL)

  const width = (typeface) => measure(view.setTypeface(typeface)).width

  const normal = width(base)

  t.ok(width(Typeface.create(base, Typeface.BOLD)) > normal, 'in a style')
  t.ok(width(Typeface.create(base, 900, false)) > normal, 'by weight')
})

test('builds styled text out of spans', (t) => {
  const view = new TextView()
  const builder = new SpannableStringBuilder()

  builder.append('Hello, ').append(new SpannableStringBuilder().append('world'))

  t.equal(builder.length(), 12, 'length')

  const flags = Spanned.SPAN_EXCLUSIVE_EXCLUSIVE

  builder
    .setSpan(new AbsoluteSizeSpan(20, true), 0, 5, flags)
    .setSpan(new ForegroundColorSpan(0xffff0000), 0, 5, flags)
    .setSpan(new LetterSpacingSpan(2), 0, 5, flags)
    .setSpan(new StrikethroughSpan(), 7, 12, flags)
    .setSpan(new UnderlineSpan(), 7, 12, flags)
    .setSpan(new TypefaceSpan(Typeface.create('serif', Typeface.NORMAL)), 7, 12, flags)

  view.setText(builder)

  const text = view.getText()

  t.ok(text instanceof SpannedString, 'styled')
  t.equal(text.toString(), 'Hello, world', 'spans are not part of the text')
})

// A view needs a parent once it has a layout, as Android reads the layout
// parameters of the parent when the text changes.
function measuring() {
  const view = new TextView()

  new FrameGroup().addView(view)

  return view
}

function measure(view, width = Infinity) {
  const { makeMeasureSpec, AT_MOST, UNSPECIFIED } = View.MeasureSpec

  const spec =
    width === Infinity ? makeMeasureSpec(0, UNSPECIFIED) : makeMeasureSpec(width, AT_MOST)

  view.measure(spec, makeMeasureSpec(0, UNSPECIFIED))

  return {
    width: view.getMeasuredWidth(),
    height: view.getMeasuredHeight(),
    lines: view.getLineCount()
  }
}

test('measures text', (t) => {
  const view = measuring()

  t.equal(view.getLineCount(), 0, 'no lines before a layout')

  const short = measure(view.setText('Hello'))
  const long = measure(view.setText('Hello, world'))

  t.ok(short.width > 0 && short.height > 0, 'has a size')
  t.equal(short.lines, 1, 'one line')
  t.ok(long.width > short.width, 'wider when longer')
  t.ok(measure(view, Math.floor(long.width / 2)).lines > 1, 'wraps')

  view.setText('Hello').setTextSize(TypedValue.COMPLEX_UNIT_PX, 100)

  t.ok(measure(view).height > short.height, 'taller when larger')

  view.setText('iiii').setTypeface(Typeface.create('monospace', Typeface.NORMAL))

  const monospace = measure(view).width

  view.setTypeface(Typeface.create('serif', Typeface.NORMAL))

  t.ok(monospace > measure(view).width, 'in a family')
})

test('measures styled text', (t) => {
  const view = measuring()

  const plain = new SpannableStringBuilder().append('Hello')
  const large = new SpannableStringBuilder().append('Hello')

  large.setSpan(new AbsoluteSizeSpan(100), 0, 5, Spanned.SPAN_EXCLUSIVE_EXCLUSIVE)

  const small = measure(view.setText(plain))

  t.equal(small.lines, 1, 'one line')
  t.ok(measure(view.setText(large)).height > small.height, 'taller with a larger span')
  t.ok(measure(view, small.width).lines > 1, 'wraps')

  // A line height spaces the lines apart, so the first keeps its own height.
  view.setText(new SpannableStringBuilder().append('Hello\nworld')).setLineHeight(200)

  t.equal(measure(view).height, small.height + 200, 'with a line height')
})
