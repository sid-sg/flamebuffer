#include <X11/Xlib.h>

int main() {
  XEvent event;
  Display *display = XOpenDisplay(nullptr);
  Window w =
      XCreateSimpleWindow(display, DefaultRootWindow(display), 50, 50, 250, 250,
                          1, BlackPixel(display, 0), WhitePixel(display, 0));
  XMapWindow(display, w);
  XSelectInput(display, w, ExposureMask);

  while (true) {
    XNextEvent(display, &event);
    if (event.type == Expose) {
      XDrawString(display, w, DefaultGC(display, 0), 100, 100, "Hello World!",
                  12);
    }
  }

  return 0;
}
