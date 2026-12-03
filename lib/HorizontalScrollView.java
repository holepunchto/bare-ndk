package to.holepunch.bare.ndk;

import android.content.Context;
import android.graphics.Rect;

// Android only tells a subclass that the view scrolled or got the focus.
public final class HorizontalScrollView extends android.widget.HorizontalScrollView implements Observable {
  public static final int EVENT_SCROLL_CHANGED = 1;

  private int events;

  public
  HorizontalScrollView(Context context) {
    super(context);
  }

  @Override
  public void
  setEvents(int events) {
    this.events = events;
  }

  private native void
  onScroll(int x, int y, int oldX, int oldY);

  @Override
  protected void
  onScrollChanged(int x, int y, int oldX, int oldY) {
    super.onScrollChanged(x, y, oldX, oldY);

    if ((events & EVENT_SCROLL_CHANGED) != 0) onScroll(x, y, oldX, oldY);
  }

  @Override
  protected void
  onFocusChanged(boolean focused, int direction, Rect previous) {
    super.onFocusChanged(focused, direction, previous);

    ViewEvents.focusChanged(events, this, focused, direction, previous);
  }
}
