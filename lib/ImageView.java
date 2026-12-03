package to.holepunch.bare.ndk;

import android.content.Context;
import android.graphics.Rect;

public final class ImageView extends android.widget.ImageView implements Observable {
  private int events;

  public
  ImageView(Context context) {
    super(context);
  }

  @Override
  public void
  setEvents(int events) {
    this.events = events;
  }

  @Override
  protected void
  onFocusChanged(boolean focused, int direction, Rect previous) {
    super.onFocusChanged(focused, direction, previous);

    ViewEvents.focusChanged(events, this, focused, direction, previous);
  }
}
