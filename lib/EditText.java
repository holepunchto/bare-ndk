package to.holepunch.bare.ndk;

import android.content.Context;
import android.graphics.Rect;

// Android reports text, caret and focus changes to a subclass.
public final class EditText extends android.widget.EditText implements Observable {
  public static final int EVENT_TEXT_CHANGED = 1;
  public static final int EVENT_SELECTION_CHANGED = 2;
  public static final int EVENT_EDITOR_ACTION = 8;

  private int events;

  public
  EditText(Context context) {
    super(context);
  }

  @Override
  public void
  setEvents(int events) {
    this.events = events;
  }

  private native void
  onText(CharSequence text, int start, int lengthBefore, int lengthAfter);

  private native void
  onSelection(int start, int end);

  private native void
  onAction(int action);

  // `TextView` reports an edit both to a subclass and to a watcher, with the
  // same method, so being both would deliver every edit twice. This is the
  // subclass half.
  @Override
  protected void
  onTextChanged(CharSequence text, int start, int lengthBefore, int lengthAfter) {
    super.onTextChanged(text, start, lengthBefore, lengthAfter);

    if ((events & EVENT_TEXT_CHANGED) != 0) onText(text, start, lengthBefore, lengthAfter);
  }

  @Override
  public void
  onEditorAction(int action) {
    super.onEditorAction(action);

    if ((events & EVENT_EDITOR_ACTION) != 0) onAction(action);
  }

  @Override
  protected void
  onSelectionChanged(int start, int end) {
    super.onSelectionChanged(start, end);

    // Called while the view is still being built, before anything can listen.
    if ((events & EVENT_SELECTION_CHANGED) != 0) onSelection(start, end);
  }

  @Override
  protected void
  onFocusChanged(boolean focused, int direction, Rect previous) {
    super.onFocusChanged(focused, direction, previous);

    ViewEvents.focusChanged(events, this, focused, direction, previous);
  }
}
