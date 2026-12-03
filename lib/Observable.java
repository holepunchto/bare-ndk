package to.holepunch.bare.ndk;

// Each object checks the events that are listened to itself, so one that
// nobody listens to never calls into native code.
public interface Observable {
  void
  setEvents(int events);
}
