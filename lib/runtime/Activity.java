package to.holepunch.bare;

import android.content.res.AssetManager;
import android.content.res.Configuration;
import android.os.Bundle;
import android.view.Window;
import org.json.JSONArray;
import org.json.JSONException;

public final class Activity extends android.app.Activity {
  public static final int EVENT_CONFIGURATION_CHANGED = 1;

  public static final String EXTRA_ARGS = "to.holepunch.bare.extra.ARGS";

  static {
    System.loadLibrary("bare");
  }

  // Checked here, so an activity that nobody listens to never calls into
  // native code, whose methods only exist once bare-ndk is loaded.
  private int events;

  private native void
  setup(Bundle state, AssetManager assets, String cache, String[] args);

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

    setup(state, getAssets(), getCodeCacheDir().getPath(), args());
    super.onCreate(state);
  }

  // An array extra cannot be given to `am start` as any array of strings, so
  // the arguments are a JSON array in a string extra.
  private String[]
  args() {
    String json = getIntent().getStringExtra(EXTRA_ARGS);

    if (json == null) return null;

    try {
      JSONArray array = new JSONArray(json);

      String[] args = new String[array.length()];

      for (int i = 0; i < args.length; i++) args[i] = array.getString(i);

      return args;
    } catch (JSONException e) {
      throw new IllegalArgumentException(EXTRA_ARGS + " must be a JSON array of strings", e);
    }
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
