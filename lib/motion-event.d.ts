import NDKObject = require('./object')

/** A touch, as an `android.view.MotionEvent`. */
interface NDKMotionEvent extends NDKObject {
  /** An `ACTION_*` constant. */
  getAction(): number

  /** Where the touch is, relative to the view it was dispatched to. */
  getX(): number
  getY(): number

  /** When the gesture began, in the time base of `SystemClock.uptimeMillis()`. */
  getDownTime(): number

  /** When this event happened, in the time base of `SystemClock.uptimeMillis()`. */
  getEventTime(): number

  /** Return the event to the pool it came from. It cannot be used afterwards. */
  recycle(): void
}

declare class NDKMotionEvent {
  protected constructor()

  /**
   * Create an event for a single pointer at `x` and `y`. Both times are in the time base of
   * `SystemClock.uptimeMillis()`, and `action` is an `ACTION_*` constant.
   */
  static obtain(
    downTime: number,
    eventTime: number,
    action: number,
    x: number,
    y: number,
    metaState?: number
  ): NDKMotionEvent | null

  static readonly ACTION_DOWN: number
  static readonly ACTION_UP: number
  static readonly ACTION_MOVE: number
  static readonly ACTION_CANCEL: number
}

export = NDKMotionEvent
