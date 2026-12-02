import { Wrapper } from 'bare-jni-registry'
import NDKObject = require('./object')
import NDKDrawable = require('./drawable')
import NDKMotionEvent = require('./motion-event')
import NDKWindowInsets = require('./window-insets')
import NDKWindowInsetsController = require('./window-insets-controller')

/** The base of every view, as an `android.view.View`. */
interface NDKView<M extends Record<keyof M, unknown[]> = {}> extends NDKObject<M> {
  readonly width: number

  readonly height: number

  readonly scrollX: number

  readonly scrollY: number

  setPadding(left: number, top: number, right: number, bottom: number): this

  scrollTo(x: number, y: number): this

  /** Shows and hides parts of the window, such as the keyboard. `null` until the view is attached. */
  readonly windowInsetsController: NDKWindowInsetsController | null

  /** Where the view is in its window. */
  readonly locationInWindow: { x: number; y: number }

  /** Pass a touch down to the view, or the child under it. `true` if something handled it. */
  dispatchTouchEvent(event: NDKMotionEvent): boolean

  /** The topmost view of the hierarchy the view is in, which is the view itself if it has no parent. */
  readonly rootView: NDKView

  /** What covers the window, such as the system bars. `null` until the view is attached. */
  readonly rootWindowInsets: NDKWindowInsets | null

  enabled: boolean

  /** Whether Android draws its highlight over the view when it has focus. */
  defaultFocusHighlightEnabled: boolean

  /** One of `NDKView.VISIBLE`, `INVISIBLE` or `GONE`. */
  visibility: number

  /** How opaque the view is, from 0 to 1. */
  alpha: number

  translationX: number

  translationY: number

  translationZ: number

  scaleX: number

  scaleY: number

  /** The rotation in degrees. */
  rotation: number

  rotationX: number

  rotationY: number

  /** The point the view is scaled and rotated around. */
  pivotX: number

  pivotY: number

  /** How far the camera is from the view, for `rotationX` and `rotationY`. */
  cameraDistance: number

  /** How far the view is raised, which decides its shadow. */
  elevation: number

  outlineAmbientShadowColor: number

  outlineSpotShadowColor: number

  /** Whether the view is clipped to the outline of its background. */
  clipToOutline: boolean

  /** What the view draws behind its content, such as a `NDKGradientDrawable`. */
  get background(): NDKDrawable | null
  set background(value: Wrapper)

  set backgroundColor(value: number)

  /** Measure the view, with specs from `NDKView.MeasureSpec.makeMeasureSpec()`. */
  measure(widthMeasureSpec: number, heightMeasureSpec: number): this

  /** The width from the last `measure()`. */
  readonly measuredWidth: number

  /** The height from the last `measure()`. */
  readonly measuredHeight: number

  /** Tell the drawables of the view about its state, such as whether it is checked. */
  refreshDrawableState(): this

  /** Finish any animation the drawables of the view run to their current state. */
  jumpDrawablesToCurrentState(): this
}

declare class NDKView<M extends Record<keyof M, unknown[]> = {}> {
  protected constructor()

  static readonly VISIBLE: number
  static readonly INVISIBLE: number

  /** Hidden and left out of layout. */
  static readonly GONE: number

  /** Measure specs, as `android.view.View.MeasureSpec`. */
  static readonly MeasureSpec: {
    readonly UNSPECIFIED: number
    readonly EXACTLY: number
    readonly AT_MOST: number

    makeMeasureSpec(size: number, mode: number): number
  }
}

export = NDKView
