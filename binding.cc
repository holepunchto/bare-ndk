#include <assert.h>
#include <bare.h>
#include <js.h>
#include <utf.h>

#include "lib/activity.h"
#include "lib/alert-dialog.h"
#include "lib/bitmap.h"
#include "lib/bridging.h"
#include "lib/drawable.h"
#include "lib/edit-text.h"
#include "lib/progress-bar.h"
#include "lib/choreographer.h"
#include "lib/color-state-list.h"
#include "lib/frame-callback.h"
#include "lib/switch.h"
#include "lib/frame-group.h"
#include "lib/image-view.h"
#include "lib/motion-event.h"
#include "lib/resources.h"
#include "lib/scroll-view.h"
#include "lib/span.h"
#include "lib/spannable-string-builder.h"
#include "lib/char-sequence.h"
#include "lib/system-clock.h"
#include "lib/text-view.h"
#include "lib/theme.h"
#include "lib/typeface.h"
#include "lib/view-group.h"
#include "lib/clip-data.h"
#include "lib/clipboard-manager.h"
#include "lib/ui-mode-manager.h"
#include "lib/view.h"
#include "lib/web-settings.h"
#include "lib/window.h"
#include "lib/window-insets.h"
#include "lib/window-insets-controller.h"
#include "lib/web-view.h"

static js_value_t *
bare_ndk_exports(js_env_t *env, js_value_t *exports) {
  int err;

  // JNI has no ambient environment, so the registry is given the activity's.
  bare_jni_attach(bare_native_activity->env);

  bare_ndk_state_t *state = bare_ndk_state_create(env, exports);

  bare_ndk_activity_register(bare_native_activity->env);
  bare_ndk_frame_group_register(bare_native_activity->env);
  bare_ndk_scroll_view_register(bare_native_activity->env);
  bare_ndk_edit_text_register(bare_native_activity->env);
  bare_ndk_frame_callback_register(bare_native_activity->env);
  bare_ndk_switch_register(bare_native_activity->env);
  bare_ndk_alert_dialog_register(bare_native_activity->env);

  // The registry's own functions take the registry, not the state around it.
#define R(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, state->registry, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  bare_ndk_drawable_exports(env, exports);
  bare_ndk_color_state_list_exports(env, exports);
  bare_ndk_window_exports(env, exports);
  bare_ndk_system_clock_exports(env, exports);
  bare_ndk_window_insets_controller_exports(env, exports);
  bare_ndk_choreographer_exports(env, exports);
  bare_ndk_ui_mode_manager_exports(env, exports);
  bare_ndk_progress_bar_exports(env, exports);
  bare_ndk_window_insets_exports(env, exports);
  bare_ndk_resources_exports(env, exports);
  bare_ndk_theme_exports(env, exports);
  bare_ndk_activity_exports(env, exports);
  bare_ndk_frame_callback_exports(env, exports);
  bare_ndk_clip_data_exports(env, exports);
  bare_ndk_clipboard_manager_exports(env, exports);
  bare_ndk_bitmap_exports(env, exports);
  bare_ndk_char_sequence_exports(env, exports);
  bare_ndk_spannable_string_builder_exports(env, exports);
  bare_ndk_span_exports(env, exports);
  bare_ndk_typeface_exports(env, exports);
  bare_ndk_image_view_exports(env, exports);
  bare_ndk_motion_event_exports(env, exports);
  bare_ndk_view_group_exports(env, exports);
  bare_ndk_web_settings_exports(env, exports);
  bare_ndk_web_view_exports(env, exports);
  bare_ndk_alert_dialog_exports(env, exports);
  bare_ndk_scroll_view_exports(env, exports);
  bare_ndk_frame_group_exports(env, exports);
  bare_ndk_switch_exports(env, exports);
  bare_ndk_edit_text_exports(env, exports);
  bare_ndk_view_exports(env, exports);
  bare_ndk_text_view_exports(env, exports);

  R("claim", bare_jni_claim)
  R("wrapper", bare_jni_wrapper)
  R("registrySize", bare_jni_registry_size)
  R("handle", bare_jni_handle)
  R("adopt", bare_jni_adopt)



































#undef R

#define V(name, n) \
  { \
    js_value_t *val; \
    err = js_create_int32(env, n, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("FRAME_CALLBACK_EVENT_FRAME", bare_ndk_frame_callback_event_frame)

  V("ALERT_DIALOG_EVENT_CLICK", bare_ndk_alert_dialog_event_click)
  V("ALERT_DIALOG_EVENT_CANCEL", bare_ndk_alert_dialog_event_cancel)
  V("SWITCH_EVENT_CHECKED_CHANGED", bare_ndk_switch_event_checked_changed)
  V("SWITCH_EVENT_FOCUS_CHANGED", bare_ndk_switch_event_focus_changed)

  V("EDIT_TEXT_EVENT_TEXT_CHANGED", bare_ndk_edit_text_event_text_changed)
  V("EDIT_TEXT_EVENT_SELECTION_CHANGED", bare_ndk_edit_text_event_selection_changed)
  V("EDIT_TEXT_EVENT_FOCUS_CHANGED", bare_ndk_edit_text_event_focus_changed)
  V("EDIT_TEXT_EVENT_EDITOR_ACTION", bare_ndk_edit_text_event_editor_action)

  V("ACTIVITY_EVENT_CONFIGURATION_CHANGED", bare_ndk_activity_event_configuration_changed)

  V("FRAME_GROUP_EVENT_SIZE_CHANGED", bare_ndk_frame_group_event_size_changed)
  V("FRAME_GROUP_EVENT_INSETS_CHANGED", bare_ndk_frame_group_event_insets_changed)
  V("FRAME_GROUP_EVENT_CONFIGURATION_CHANGED", bare_ndk_frame_group_event_configuration_changed)
  V("SCROLL_VIEW_EVENT_SCROLL_CHANGED", bare_ndk_scroll_view_event_scroll_changed)

  V("FRAME_GROUP_EVENT_DOWN", bare_ndk_frame_group_event_down)
  V("FRAME_GROUP_EVENT_MOVE", bare_ndk_frame_group_event_move)
  V("FRAME_GROUP_EVENT_UP", bare_ndk_frame_group_event_up)
  V("FRAME_GROUP_EVENT_CANCEL", bare_ndk_frame_group_event_cancel)

  V("MOTION_EVENT_ACTION_DOWN", bare_ndk__motion_event_constant("ACTION_DOWN"))
  V("MOTION_EVENT_ACTION_UP", bare_ndk__motion_event_constant("ACTION_UP"))
  V("MOTION_EVENT_ACTION_MOVE", bare_ndk__motion_event_constant("ACTION_MOVE"))
  V("MOTION_EVENT_ACTION_CANCEL", bare_ndk__motion_event_constant("ACTION_CANCEL"))

  V("WINDOW_INSETS_TYPE_SYSTEM_BARS", bare_ndk__window_insets_type("systemBars"))

  V("DIALOG_INTERFACE_BUTTON_POSITIVE", bare_ndk__dialog_interface_constant("BUTTON_POSITIVE"))
  V("DIALOG_INTERFACE_BUTTON_NEGATIVE", bare_ndk__dialog_interface_constant("BUTTON_NEGATIVE"))
  V("DIALOG_INTERFACE_BUTTON_NEUTRAL", bare_ndk__dialog_interface_constant("BUTTON_NEUTRAL"))

  V("UI_MODE_NIGHT_MASK", bare_ndk__configuration_constant("UI_MODE_NIGHT_MASK"))
  V("UI_MODE_NIGHT_UNDEFINED", bare_ndk__configuration_constant("UI_MODE_NIGHT_UNDEFINED"))
  V("UI_MODE_NIGHT_NO", bare_ndk__configuration_constant("UI_MODE_NIGHT_NO"))
  V("UI_MODE_NIGHT_YES", bare_ndk__configuration_constant("UI_MODE_NIGHT_YES"))

  V("VIEW_VISIBLE", bare_ndk__view_constant("VISIBLE"))
  V("VIEW_INVISIBLE", bare_ndk__view_constant("INVISIBLE"))
  V("VIEW_GONE", bare_ndk__view_constant("GONE"))

  V("MEASURE_SPEC_UNSPECIFIED", bare_ndk__measure_spec_constant("UNSPECIFIED"))
  V("MEASURE_SPEC_EXACTLY", bare_ndk__measure_spec_constant("EXACTLY"))
  V("MEASURE_SPEC_AT_MOST", bare_ndk__measure_spec_constant("AT_MOST"))

  V("UI_MODE_MANAGER_MODE_NIGHT_AUTO", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_AUTO"))
  V("UI_MODE_MANAGER_MODE_NIGHT_CUSTOM", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_CUSTOM"))
  V("UI_MODE_MANAGER_MODE_NIGHT_NO", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_NO"))
  V("UI_MODE_MANAGER_MODE_NIGHT_YES", bare_ndk__ui_mode_manager_constant("MODE_NIGHT_YES"))
  V("WINDOW_INSETS_TYPE_DISPLAY_CUTOUT", bare_ndk__window_insets_type("displayCutout"))
  V("WINDOW_INSETS_TYPE_IME", bare_ndk__window_insets_type("ime"))
#undef V

  return exports;
}

BARE_MODULE(bare_ndk, bare_ndk_exports)
