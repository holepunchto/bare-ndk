import { Wrapper } from 'bare-jni-registry'
import NDKObject = require('./object')
import NDKDrawable = require('./drawable')
import NDKMotionEvent = require('./motion-event')
import NDKWindowInsets = require('./window-insets')
import NDKWindowInsetsController = require('./window-insets-controller')

/** The base of every view, as an `android.view.View`. */
interface NDKView<M extends Record<keyof M, unknown[]> = {}> extends NDKObject<NDKView.Events & M> {
  getWidth(): number

  getHeight(): number

  getScrollX(): number

  getScrollY(): number

  setPadding(left: number, top: number, right: number, bottom: number): this

  scrollTo(x: number, y: number): this

  /** Shows and hides parts of the window, such as the keyboard. `null` until the view is attached. */
  getWindowInsetsController(): NDKWindowInsetsController | null

  /** Where the view is in its window, as its x and y. */
  getLocationInWindow(): [x: number, y: number]

  /** Pass a touch down to the view, or the child under it. `true` if something handled it. */
  dispatchTouchEvent(event: NDKMotionEvent): boolean

  /** The topmost view of the hierarchy the view is in, which is the view itself if it has no parent. */
  getRootView(): NDKView

  /** What covers the window, such as the system bars. `null` until the view is attached. */
  getRootWindowInsets(): NDKWindowInsets | null

  /**
   * Take the focus. `true` if the view took it. Taking the focus does not show the soft keyboard,
   * which `getWindowInsetsController().show(WindowInsets.Type.ime())` does.
   */
  requestFocus(): boolean

  clearFocus(): this

  /**
   * Whether the view can take the focus once the screen has been touched. Android then only gives
   * the focus to views made for it, such as a field.
   */
  setFocusableInTouchMode(focusable: boolean): this

  isEnabled(): boolean

  setEnabled(enabled: boolean): this

  /** Whether Android draws its highlight over the view when it has focus. */
  getDefaultFocusHighlightEnabled(): boolean

  setDefaultFocusHighlightEnabled(defaultFocusHighlightEnabled: boolean): this

  /** One of `NDKView.VISIBLE`, `INVISIBLE` or `GONE`. */
  getVisibility(): number

  setVisibility(visibility: number): this

  /** How opaque the view is, from 0 to 1. */
  getAlpha(): number

  setAlpha(alpha: number): this

  getTranslationX(): number

  setTranslationX(translationX: number): this

  getTranslationY(): number

  setTranslationY(translationY: number): this

  getTranslationZ(): number

  setTranslationZ(translationZ: number): this

  getScaleX(): number

  setScaleX(scaleX: number): this

  getScaleY(): number

  setScaleY(scaleY: number): this

  /** The rotation in degrees. */
  getRotation(): number

  setRotation(rotation: number): this

  getRotationX(): number

  setRotationX(rotationX: number): this

  getRotationY(): number

  setRotationY(rotationY: number): this

  /** The point the view is scaled and rotated around. */
  getPivotX(): number

  setPivotX(pivotX: number): this

  getPivotY(): number

  setPivotY(pivotY: number): this

  /** How far the camera is from the view, for `setRotationX()` and `setRotationY()`. */
  getCameraDistance(): number

  setCameraDistance(cameraDistance: number): this

  /** How far the view is raised, which decides its shadow. */
  getElevation(): number

  setElevation(elevation: number): this

  getOutlineAmbientShadowColor(): number

  setOutlineAmbientShadowColor(outlineAmbientShadowColor: number): this

  getOutlineSpotShadowColor(): number

  setOutlineSpotShadowColor(outlineSpotShadowColor: number): this

  /** Whether the view is clipped to the outline of its background. */
  getClipToOutline(): boolean

  setClipToOutline(clipToOutline: boolean): this

  /** What the view draws behind its content, such as a `NDKGradientDrawable`. */
  getBackground(): NDKDrawable | null
  /** Use `background`, or draw no background when `null`. */
  setBackground(background: Wrapper | null): this

  /** Draw `color` behind the content of the view, replacing its background. */
  setBackgroundColor(color: number): this

  /** Measure the view, with specs from `NDKView.MeasureSpec.makeMeasureSpec()`. */
  measure(widthMeasureSpec: number, heightMeasureSpec: number): this

  /** The width from the last `measure()`. */
  getMeasuredWidth(): number

  /** The height from the last `measure()`. */
  getMeasuredHeight(): number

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

  /** The directions focus moves in. */
  static readonly FOCUS_BACKWARD: 1
  static readonly FOCUS_FORWARD: 2
  static readonly FOCUS_LEFT: 17
  static readonly FOCUS_UP: 33
  static readonly FOCUS_RIGHT: 66
  static readonly FOCUS_DOWN: 130

  /** Measure specs, as `android.view.View.MeasureSpec`. */
  static readonly MeasureSpec: {
    readonly UNSPECIFIED: number
    readonly EXACTLY: number
    readonly AT_MOST: number

    makeMeasureSpec(size: number, mode: number): number
  }
}

declare namespace NDKView {
  export interface Events {
    /**
     * The view got or lost the focus. `direction` is a `View.FOCUS_*` constant or 0, and
     * `previous` is where the focus was before, or `null`.
     */
    focusChanged: [
      focused: boolean,
      direction: number,
      previous: { left: number; top: number; right: number; bottom: number } | null
    ]
  }
}

export = NDKView
