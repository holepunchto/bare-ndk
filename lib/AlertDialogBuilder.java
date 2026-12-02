package to.holepunch.bare.ndk;

import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;

// A dialog reports its buttons and its cancelling to listeners, so the builder
// is that listener for every dialog it creates.
public final class AlertDialogBuilder extends AlertDialog.Builder implements DialogInterface.OnClickListener, DialogInterface.OnCancelListener {
  public
  AlertDialogBuilder(Context context) {
    super(context);

    setOnCancelListener(this);
  }

  private native void
  onDialogClick(DialogInterface dialog, int which);

  private native void
  onDialogCancel(DialogInterface dialog);

  @Override
  public void
  onClick(DialogInterface dialog, int which) {
    onDialogClick(dialog, which);
  }

  @Override
  public void
  onCancel(DialogInterface dialog) {
    onDialogCancel(dialog);
  }
}
