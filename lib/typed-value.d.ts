/** The fields of an `android.util.TypedValue`. */
interface NDKTypedValue {
  type: number
  data: number
  resourceId: number
}

/** The units a length can be given in. */
declare const NDKTypedValue: {
  readonly COMPLEX_UNIT_PX: 0
  readonly COMPLEX_UNIT_DIP: 1
  readonly COMPLEX_UNIT_SP: 2
  readonly COMPLEX_UNIT_PT: 3
  readonly COMPLEX_UNIT_IN: 4
  readonly COMPLEX_UNIT_MM: 5
}

export = NDKTypedValue
