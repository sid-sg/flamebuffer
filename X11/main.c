#include <X11/X.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum { WIDTH = 320, HEIGHT = 240 };
constexpr int WINDOW_SCALE = 3;

unsigned char title_text[] = "flamebuffer";

static uint32_t framebuffer[WIDTH * HEIGHT];

int main() {
  XEvent event;

  Display *display = XOpenDisplay(nullptr);
  if (!display) {
    fprintf(stderr, "Error: Could not open the display. XOpenDisplay failed\n");
    return EXIT_FAILURE;
  }

  Window window = XCreateSimpleWindow(display, XDefaultRootWindow(display), 0,
                                      0, WIDTH * WINDOW_SCALE,
                                      HEIGHT * WINDOW_SCALE, 0, 0, 0x00000000);
  XTextProperty title = {
      .value = title_text,
      .encoding = XA_STRING,
      .format = 8,
      .nitems = sizeof(title_text) - 1,
  };

  // set title in window
  XSetWMProperties(display, window, &title, nullptr, nullptr, 0, nullptr,
                   nullptr, nullptr);

  // According to X11 ICCCM spec
  Atom wm_delete_window = XInternAtom(display, "WM_DELETE_WINDOW", false);
  XSetWMProtocols(display, window, &wm_delete_window, 1);

  // GC gc = XCreateGC(display, window, 0, nullptr);

  XMapWindow(display, window);

  XSelectInput(display, window, KeyPressMask);

  bool is_running = true;

  while (is_running) {
    XNextEvent(display, &event);

    switch (event.type) {

    case ClientMessage: {
      if ((Atom)event.xclient.data.l[0] == wm_delete_window) {
        is_running = false;
      }
      break;
    }
    case KeyPress: {
      printf("some key has been pressed\n");
      break;
    }
    }
  }

  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}
