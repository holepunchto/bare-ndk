package to.holepunch.bare.ndk;

import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.net.Uri;

public final class Activity {
  public static boolean
  openURL(android.app.Activity activity, String url) {
    Uri uri = Uri.parse(url).normalizeScheme();
    if (!"https".equals(uri.getScheme()) && !"http".equals(uri.getScheme())) return false;
    if (uri.getHost() == null || uri.getHost().isEmpty()) return false;

    Intent intent = new Intent(Intent.ACTION_VIEW, uri).addCategory(Intent.CATEGORY_BROWSABLE);

    try {
      activity.startActivity(intent);
      return true;
    } catch (ActivityNotFoundException | SecurityException e) {
      return false;
    }
  }
}
