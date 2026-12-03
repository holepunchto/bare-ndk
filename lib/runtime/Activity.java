package to.holepunch.bare;

import android.content.res.AssetManager;
import android.content.res.Configuration;
import android.os.Bundle;
import android.view.Window;

public final class Activity extends android.app.Activity {
  public static final int EVENT_CONFIGURATION_CHANGED = 1;

  static {
    System.loadLibrary("bare");
  }

  // Checked here, so an activity that nobody listens to never calls into
  // native code, whose methods only exist once bare-ndk is loaded.
  private int events;

  private native void
  setup(Bundle state, AssetManager assets, String cache);

  private native void
  teardown();

  private native void
  suspend();

  private native void
  resume();

  private native void
  onConfiguration(Configuration configuration);

  public void
  setEvents(int events) {
    this.events = events;
  }

  @Override
  protected void
  onCreate(Bundle state) {
    // The tree fills the whole window, so there is no room for a title bar: no
    // inset describes it and nothing can be laid out under it.
    requestWindowFeature(Window.FEATURE_NO_TITLE);

    setup(state, getAssets(), getCodeCacheDir().getPath());
    super.onCreate(state);
  }

  // V8 cannot be initialised twice in one process, so the runtime outlives a
  // configuration change and ends with the process.
  @Override
  protected void
  onDestroy() {
    super.onDestroy();

    if (isChangingConfigurations()) return;

    teardown();

    System.exit(0);
  }

  // A view only hears of a change while it is attached, so one made during a
  // change misses it. The activity hears of every change.
  @Override
  public void
  onConfigurationChanged(Configuration configuration) {
    super.onConfigurationChanged(configuration);

    if ((events & EVENT_CONFIGURATION_CHANGED) != 0) onConfiguration(configuration);
  }

  protected void
  onPause() {
    suspend();
    super.onPause();
  }

  protected void
  onResume() {
    resume();
    super.onResume();
  }
}
