package to.holepunch.bare.ndk;

import android.graphics.Rect;
import android.view.View;

// Android only tells a subclass that a view got or lost the focus, so every
// view subclass reports it here. The bit is above those of the subclasses.
public final class ViewEvents {
  public static final int EVENT_FOCUS_CHANGED = 1 << 16;

  private ViewEvents() {}

  public static void
  focusChanged(int events, View view, boolean focused, int direction, Rect previous) {
    if ((events & EVENT_FOCUS_CHANGED) != 0) onFocus(view, focused, direction, previous);
  }

  private static native void
  onFocus(View view, boolean focused, int direction, Rect previous);
}
