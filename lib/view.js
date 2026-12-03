const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKObject = require('./object')
const NDKDrawable = require('./drawable')
const NDKWindowInsets = require('./window-insets')
const NDKWindowInsetsController = require('./window-insets-controller')

module.exports = exports = class NDKView extends NDKObject {
  getWidth() {
    return binding.viewWidth(this._tag)
  }

  getHeight() {
    return binding.viewHeight(this._tag)
  }

  getScrollX() {
    return binding.viewScrollX(this._tag)
  }

  getScrollY() {
    return binding.viewScrollY(this._tag)
  }

  setPadding(left, top, right, bottom) {
    binding.viewSetPadding(this._tag, left, top, right, bottom)

    return this
  }

  scrollTo(x, y) {
    binding.viewScrollTo(this._tag, x, y)

    return this
  }

  getWindowInsetsController() {
    return wrap(NDKWindowInsetsController, binding.viewWindowInsetsController(this._tag))
  }

  getLocationInWindow() {
    return binding.viewLocationInWindow(this._tag)
  }

  dispatchTouchEvent(event) {
    return binding.viewDispatchTouchEvent(this._tag, adopt(event))
  }

  getRootView() {
    return wrap(NDKView, binding.viewRootView(this._tag))
  }

  getRootWindowInsets() {
    return wrap(NDKWindowInsets, binding.viewRootWindowInsets(this._tag))
  }

  requestFocus() {
    return binding.viewRequestFocus(this._tag)
  }

  clearFocus() {
    binding.viewClearFocus(this._tag)

    return this
  }

  isEnabled() {
    return binding.viewEnabled(this._tag)
  }

  setEnabled(enabled) {
    binding.viewEnabled(this._tag, enabled)

    return this
  }

  getDefaultFocusHighlightEnabled() {
    return binding.viewDefaultFocusHighlightEnabled(this._tag)
  }

  setDefaultFocusHighlightEnabled(defaultFocusHighlightEnabled) {
    binding.viewDefaultFocusHighlightEnabled(this._tag, defaultFocusHighlightEnabled)

    return this
  }

  getVisibility() {
    return binding.viewVisibility(this._tag)
  }

  setVisibility(visibility) {
    binding.viewVisibility(this._tag, visibility)

    return this
  }

  getAlpha() {
    return binding.viewAlpha(this._tag)
  }

  setAlpha(alpha) {
    binding.viewAlpha(this._tag, alpha)

    return this
  }

  getTranslationX() {
    return binding.viewTranslationX(this._tag)
  }

  setTranslationX(translationX) {
    binding.viewTranslationX(this._tag, translationX)

    return this
  }

  getTranslationY() {
    return binding.viewTranslationY(this._tag)
  }

  setTranslationY(translationY) {
    binding.viewTranslationY(this._tag, translationY)

    return this
  }

  getTranslationZ() {
    return binding.viewTranslationZ(this._tag)
  }

  setTranslationZ(translationZ) {
    binding.viewTranslationZ(this._tag, translationZ)

    return this
  }

  getScaleX() {
    return binding.viewScaleX(this._tag)
  }

  setScaleX(scaleX) {
    binding.viewScaleX(this._tag, scaleX)

    return this
  }

  getScaleY() {
    return binding.viewScaleY(this._tag)
  }

  setScaleY(scaleY) {
    binding.viewScaleY(this._tag, scaleY)

    return this
  }

  getRotation() {
    return binding.viewRotation(this._tag)
  }

  setRotation(rotation) {
    binding.viewRotation(this._tag, rotation)

    return this
  }

  getRotationX() {
    return binding.viewRotationX(this._tag)
  }

  setRotationX(rotationX) {
    binding.viewRotationX(this._tag, rotationX)

    return this
  }

  getRotationY() {
    return binding.viewRotationY(this._tag)
  }

  setRotationY(rotationY) {
    binding.viewRotationY(this._tag, rotationY)

    return this
  }

  getPivotX() {
    return binding.viewPivotX(this._tag)
  }

  setPivotX(pivotX) {
    binding.viewPivotX(this._tag, pivotX)

    return this
  }

  getPivotY() {
    return binding.viewPivotY(this._tag)
  }

  setPivotY(pivotY) {
    binding.viewPivotY(this._tag, pivotY)

    return this
  }

  getCameraDistance() {
    return binding.viewCameraDistance(this._tag)
  }

  setCameraDistance(cameraDistance) {
    binding.viewCameraDistance(this._tag, cameraDistance)

    return this
  }

  getElevation() {
    return binding.viewElevation(this._tag)
  }

  setElevation(elevation) {
    binding.viewElevation(this._tag, elevation)

    return this
  }

  getOutlineAmbientShadowColor() {
    return binding.viewOutlineAmbientShadowColor(this._tag)
  }

  setOutlineAmbientShadowColor(outlineAmbientShadowColor) {
    binding.viewOutlineAmbientShadowColor(this._tag, outlineAmbientShadowColor | 0)

    return this
  }

  getOutlineSpotShadowColor() {
    return binding.viewOutlineSpotShadowColor(this._tag)
  }

  setOutlineSpotShadowColor(outlineSpotShadowColor) {
    binding.viewOutlineSpotShadowColor(this._tag, outlineSpotShadowColor | 0)

    return this
  }

  getClipToOutline() {
    return binding.viewClipToOutline(this._tag)
  }

  setClipToOutline(clipToOutline) {
    binding.viewClipToOutline(this._tag, clipToOutline)

    return this
  }

  getBackground() {
    return wrap(NDKDrawable, binding.viewBackground(this._tag))
  }

  setBackground(background) {
    binding.viewBackground(this._tag, adopt(background))

    return this
  }

  // An Android colour is ARGB packed into a signed 32 bit integer.
  setBackgroundColor(color) {
    binding.viewBackgroundColor(this._tag, color | 0)

    return this
  }

  measure(widthMeasureSpec, heightMeasureSpec) {
    binding.viewMeasure(this._tag, widthMeasureSpec, heightMeasureSpec)

    return this
  }

  getMeasuredWidth() {
    return binding.viewMeasuredWidth(this._tag)
  }

  getMeasuredHeight() {
    return binding.viewMeasuredHeight(this._tag)
  }

  refreshDrawableState() {
    binding.viewRefreshDrawableState(this._tag)

    return this
  }

  jumpDrawablesToCurrentState() {
    binding.viewJumpDrawablesToCurrentState(this._tag)

    return this
  }
}

exports.VISIBLE = binding.VIEW_VISIBLE
exports.INVISIBLE = binding.VIEW_INVISIBLE
exports.GONE = binding.VIEW_GONE

exports.FOCUS_BACKWARD = 1
exports.FOCUS_FORWARD = 2
exports.FOCUS_LEFT = 17
exports.FOCUS_UP = 33
exports.FOCUS_RIGHT = 66
exports.FOCUS_DOWN = 130

exports.MeasureSpec = {
  UNSPECIFIED: binding.MEASURE_SPEC_UNSPECIFIED,
  EXACTLY: binding.MEASURE_SPEC_EXACTLY,
  AT_MOST: binding.MEASURE_SPEC_AT_MOST,

  makeMeasureSpec(size, mode) {
    return binding.viewMakeMeasureSpec(size, mode)
  }
}
