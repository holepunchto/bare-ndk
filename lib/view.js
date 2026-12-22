const binding = require('../binding')
const wrap = require('./wrap')
const { adopt } = require('./handle')
const NDKObject = require('./object')
const NDKDrawable = require('./drawable')
const NDKWindowInsets = require('./window-insets')
const NDKWindowInsetsController = require('./window-insets-controller')

module.exports = exports = class NDKView extends NDKObject {
  static _events = {
    focusChanged: binding.VIEW_EVENT_FOCUS_CHANGED
  }

  getWidth() {
    return binding.viewGetWidth(this._tag)
  }

  getHeight() {
    return binding.viewGetHeight(this._tag)
  }

  getScrollX() {
    return binding.viewGetScrollX(this._tag)
  }

  getScrollY() {
    return binding.viewGetScrollY(this._tag)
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
    return wrap(NDKWindowInsetsController, binding.viewGetWindowInsetsController(this._tag))
  }

  getLocationInWindow() {
    return binding.viewGetLocationInWindow(this._tag)
  }

  dispatchTouchEvent(event) {
    return binding.viewDispatchTouchEvent(this._tag, adopt(event))
  }

  getRootView() {
    return wrap(NDKView, binding.viewGetRootView(this._tag))
  }

  getRootWindowInsets() {
    return wrap(NDKWindowInsets, binding.viewGetRootWindowInsets(this._tag))
  }

  requestFocus() {
    return binding.viewRequestFocus(this._tag)
  }

  clearFocus() {
    binding.viewClearFocus(this._tag)

    return this
  }

  setFocusableInTouchMode(focusable) {
    binding.viewSetFocusableInTouchMode(this._tag, focusable)

    return this
  }

  isEnabled() {
    return binding.viewIsEnabled(this._tag)
  }

  setEnabled(enabled) {
    binding.viewSetEnabled(this._tag, enabled)

    return this
  }

  getDefaultFocusHighlightEnabled() {
    return binding.viewGetDefaultFocusHighlightEnabled(this._tag)
  }

  setDefaultFocusHighlightEnabled(defaultFocusHighlightEnabled) {
    binding.viewSetDefaultFocusHighlightEnabled(this._tag, defaultFocusHighlightEnabled)

    return this
  }

  getVisibility() {
    return binding.viewGetVisibility(this._tag)
  }

  setVisibility(visibility) {
    binding.viewSetVisibility(this._tag, visibility)

    return this
  }

  getAlpha() {
    return binding.viewGetAlpha(this._tag)
  }

  setAlpha(alpha) {
    binding.viewSetAlpha(this._tag, alpha)

    return this
  }

  getTranslationX() {
    return binding.viewGetTranslationX(this._tag)
  }

  setTranslationX(translationX) {
    binding.viewSetTranslationX(this._tag, translationX)

    return this
  }

  getTranslationY() {
    return binding.viewGetTranslationY(this._tag)
  }

  setTranslationY(translationY) {
    binding.viewSetTranslationY(this._tag, translationY)

    return this
  }

  getTranslationZ() {
    return binding.viewGetTranslationZ(this._tag)
  }

  setTranslationZ(translationZ) {
    binding.viewSetTranslationZ(this._tag, translationZ)

    return this
  }

  getScaleX() {
    return binding.viewGetScaleX(this._tag)
  }

  setScaleX(scaleX) {
    binding.viewSetScaleX(this._tag, scaleX)

    return this
  }

  getScaleY() {
    return binding.viewGetScaleY(this._tag)
  }

  setScaleY(scaleY) {
    binding.viewSetScaleY(this._tag, scaleY)

    return this
  }

  getRotation() {
    return binding.viewGetRotation(this._tag)
  }

  setRotation(rotation) {
    binding.viewSetRotation(this._tag, rotation)

    return this
  }

  getRotationX() {
    return binding.viewGetRotationX(this._tag)
  }

  setRotationX(rotationX) {
    binding.viewSetRotationX(this._tag, rotationX)

    return this
  }

  getRotationY() {
    return binding.viewGetRotationY(this._tag)
  }

  setRotationY(rotationY) {
    binding.viewSetRotationY(this._tag, rotationY)

    return this
  }

  getPivotX() {
    return binding.viewGetPivotX(this._tag)
  }

  setPivotX(pivotX) {
    binding.viewSetPivotX(this._tag, pivotX)

    return this
  }

  getPivotY() {
    return binding.viewGetPivotY(this._tag)
  }

  setPivotY(pivotY) {
    binding.viewSetPivotY(this._tag, pivotY)

    return this
  }

  getCameraDistance() {
    return binding.viewGetCameraDistance(this._tag)
  }

  setCameraDistance(cameraDistance) {
    binding.viewSetCameraDistance(this._tag, cameraDistance)

    return this
  }

  getElevation() {
    return binding.viewGetElevation(this._tag)
  }

  setElevation(elevation) {
    binding.viewSetElevation(this._tag, elevation)

    return this
  }

  getOutlineAmbientShadowColor() {
    return binding.viewGetOutlineAmbientShadowColor(this._tag)
  }

  setOutlineAmbientShadowColor(outlineAmbientShadowColor) {
    binding.viewSetOutlineAmbientShadowColor(this._tag, outlineAmbientShadowColor | 0)

    return this
  }

  getOutlineSpotShadowColor() {
    return binding.viewGetOutlineSpotShadowColor(this._tag)
  }

  setOutlineSpotShadowColor(outlineSpotShadowColor) {
    binding.viewSetOutlineSpotShadowColor(this._tag, outlineSpotShadowColor | 0)

    return this
  }

  getClipToOutline() {
    return binding.viewGetClipToOutline(this._tag)
  }

  setClipToOutline(clipToOutline) {
    binding.viewSetClipToOutline(this._tag, clipToOutline)

    return this
  }

  getBackground() {
    return wrap(NDKDrawable, binding.viewGetBackground(this._tag))
  }

  setBackground(background) {
    binding.viewSetBackground(this._tag, adopt(background))

    return this
  }

  // An Android colour is ARGB packed into a signed 32 bit integer.
  setBackgroundColor(color) {
    binding.viewSetBackgroundColor(this._tag, color | 0)

    return this
  }

  measure(widthMeasureSpec, heightMeasureSpec) {
    binding.viewMeasure(this._tag, widthMeasureSpec, heightMeasureSpec)

    return this
  }

  getMeasuredWidth() {
    return binding.viewGetMeasuredWidth(this._tag)
  }

  getMeasuredHeight() {
    return binding.viewGetMeasuredHeight(this._tag)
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

exports.VISIBLE = 0
exports.INVISIBLE = 4
exports.GONE = 8

exports.FOCUS_BACKWARD = 1
exports.FOCUS_FORWARD = 2
exports.FOCUS_LEFT = 17
exports.FOCUS_UP = 33
exports.FOCUS_RIGHT = 66
exports.FOCUS_DOWN = 130

exports.MeasureSpec = {
  UNSPECIFIED: 0,
  EXACTLY: 1 << 30,
  AT_MOST: 1 << 31,

  makeMeasureSpec(size, mode) {
    return binding.viewMakeMeasureSpec(size, mode)
  }
}
