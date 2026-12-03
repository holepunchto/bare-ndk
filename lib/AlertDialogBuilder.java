package to.holepunch.bare.ndk;

import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import java.util.WeakHashMap;

// A dialog reports its buttons and its cancelling to listeners, so the builder
// is that listener for every dialog it creates.
public final class AlertDialogBuilder extends AlertDialog.Builder implements DialogInterface.OnClickListener, DialogInterface.OnCancelListener {
  public static final int EVENT_CLICK = 1;
  public static final int EVENT_CANCEL = 2;

  // Kept for each dialog, as several dialogs can share a builder. Checked here,
  // so a dialog that nobody listens to never calls into native code.
  private static final WeakHashMap<DialogInterface, Integer> events = new WeakHashMap<>();

  public
  AlertDialogBuilder(Context context) {
    super(context);

    setOnCancelListener(this);
  }

  public static void
  setEvents(DialogInterface dialog, int mask) {
    events.put(dialog, mask);
  }

  private static boolean
  listening(DialogInterface dialog, int event) {
    Integer mask = events.get(dialog);

    return mask != null && (mask & event) != 0;
  }

  private native void
  onDialogClick(DialogInterface dialog, int which);

  private native void
  onDialogCancel(DialogInterface dialog);

  @Override
  public void
  onClick(DialogInterface dialog, int which) {
    if (listening(dialog, EVENT_CLICK)) onDialogClick(dialog, which);
  }

  @Override
  public void
  onCancel(DialogInterface dialog) {
    if (listening(dialog, EVENT_CANCEL)) onDialogCancel(dialog);
  }
}
