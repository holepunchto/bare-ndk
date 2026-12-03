package to.holepunch.bare.ndk;

import android.content.Context;
import android.graphics.Rect;
import android.widget.CompoundButton;

// Android tells a listener that the check changed and tells a subclass nothing,
// so the view is its own listener.
public final class Switch extends android.widget.Switch implements CompoundButton.OnCheckedChangeListener, Observable {
  public static final int EVENT_CHECKED_CHANGED = 1;

  private int events;

  public
  Switch(Context context) {
    super(context);

    setOnCheckedChangeListener(this);
  }

  @Override
  public void
  setEvents(int events) {
    this.events = events;
  }

  private native void
  onChecked(boolean checked);

  @Override
  public void
  onCheckedChanged(CompoundButton button, boolean checked) {
    if ((events & EVENT_CHECKED_CHANGED) != 0) onChecked(checked);
  }

  @Override
  protected void
  onFocusChanged(boolean focused, int direction, Rect previous) {
    super.onFocusChanged(focused, direction, previous);

    ViewEvents.focusChanged(events, this, focused, direction, previous);
  }
}
