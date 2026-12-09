#include <assert.h>
#include <bare.h>
#include <js.h>
#include <utf.h>

#include "lib/activity.h"
#include "lib/alert-dialog.h"
#include "lib/bitmap.h"
#include "lib/bridging.h"
#include "lib/char-sequence.h"
#include "lib/choreographer.h"
#include "lib/clip-data.h"
#include "lib/clipboard-manager.h"
#include "lib/color-state-list.h"
#include "lib/context.h"
#include "lib/drawable.h"
#include "lib/edit-text.h"
#include "lib/file.h"
#include "lib/frame-callback.h"
#include "lib/frame-group.h"
#include "lib/image-view.h"
#include "lib/motion-event.h"
#include "lib/observable.h"
#include "lib/progress-bar.h"
#include "lib/resources.h"
#include "lib/scroll-view.h"
#include "lib/span.h"
#include "lib/spannable-string-builder.h"
#include "lib/switch.h"
#include "lib/system-clock.h"
#include "lib/text-view.h"
#include "lib/theme.h"
#include "lib/typeface.h"
#include "lib/ui-mode-manager.h"
#include "lib/view-group.h"
#include "lib/view.h"
#include "lib/web-settings.h"
#include "lib/web-view.h"
#include "lib/window-insets-controller.h"
#include "lib/window-insets.h"
#include "lib/window.h"

static js_value_t *
bare_ndk_exports(js_env_t *env, js_value_t *value) {
  int err;

  js_object_t exports(value);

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
  bare_ndk_view_register(bare_native_activity->env);

  bare_ndk_drawable_exports(env, exports);
  bare_ndk_observable_exports(env, exports);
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
  bare_ndk_context_exports(env, exports);
  bare_ndk_file_exports(env, exports);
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

  // The registry's own functions take the registry, not the state around it.
  err = js_set_property<bare_jni_claim>(env, exports, "claim", state->registry);
  assert(err == 0);

  err = js_set_property<bare_jni_wrapper>(env, exports, "wrapper", state->registry);
  assert(err == 0);

  err = js_set_property<bare_jni_registry_size>(env, exports, "registrySize", state->registry);
  assert(err == 0);

  err = js_set_property<bare_jni_handle>(env, exports, "handle", state->registry);
  assert(err == 0);

  err = js_set_property<bare_jni_adopt>(env, exports, "adopt", state->registry);
  assert(err == 0);

  return static_cast<js_value_t *>(exports);
}

BARE_MODULE(bare_ndk, bare_ndk_exports)
