/**
 * The kinds of text a field takes, as `android.text.InputType`. A type is one `TYPE_CLASS_*`
 * combined with flags and a variation of that class.
 */
export const TYPE_MASK_CLASS: 0x0000000f
export const TYPE_CLASS_TEXT: 0x00000001
export const TYPE_CLASS_NUMBER: 0x00000002
export const TYPE_CLASS_PHONE: 0x00000003
export const TYPE_NUMBER_FLAG_DECIMAL: 0x00002000
export const TYPE_TEXT_FLAG_CAP_SENTENCES: 0x00004000
export const TYPE_TEXT_FLAG_CAP_WORDS: 0x00002000
export const TYPE_TEXT_FLAG_CAP_CHARACTERS: 0x00001000
export const TYPE_TEXT_FLAG_NO_SUGGESTIONS: 0x00080000
export const TYPE_TEXT_FLAG_MULTI_LINE: 0x00020000
export const TYPE_TEXT_VARIATION_PASSWORD: 0x00000080
export const TYPE_TEXT_VARIATION_EMAIL_ADDRESS: 0x00000020
export const TYPE_TEXT_VARIATION_URI: 0x00000010
