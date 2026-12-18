#define _POSIX_C_SOURCE 200809L

#include <X11/X.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "animation.h"

unsigned char title_text[] = "flamebuffer";

enum {
  WINDOW_SCALE = 3,
  WINDOW_WIDTH = FIRE_WIDTH * WINDOW_SCALE,
  WINDOW_HEIGHT = FIRE_HEIGHT * WINDOW_SCALE,
};

uint64_t get_ticks_ms() {
  struct timespec ts;
  if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
    perror("clock_gettime");
    exit(EXIT_FAILURE);
  }
  return (uint64_t)ts.tv_sec * 1000 + (uint64_t)ts.tv_nsec / 1000000;
}

int main() {
  XEvent event;

  Display *display = XOpenDisplay(nullptr);
  if (!display) {
    fprintf(stderr, "Error: Could not open the display. XOpenDisplay failed\n");
    return EXIT_FAILURE;
  }

  Window window =
      XCreateSimpleWindow(display, XDefaultRootWindow(display), 0, 0,
                          WINDOW_WIDTH, WINDOW_HEIGHT, 0, 0, 0x00000000);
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

  XMapWindow(display, window);

  int screen = DefaultScreen(display);
  Visual *visual = DefaultVisual(display, screen);
  int depth = DefaultDepth(display, screen);

  const int bytes_per_line = WINDOW_WIDTH * 4;

  XImage *image =
      XCreateImage(display, visual, (unsigned int)depth, ZPixmap, 0, nullptr,
                   WINDOW_WIDTH, WINDOW_HEIGHT, 32, bytes_per_line);
  if (!image) {
    fprintf(stderr, "Could not create XImage\n");
    goto cleanup;
  }

  image->data = calloc(WINDOW_HEIGHT, (size_t)image->bytes_per_line);
  if (!image->data) {
    fprintf(stderr, "Could not allocate image pixels\n");
    XDestroyImage(image);
    goto cleanup;
  }

  GC gc = DefaultGC(display, screen);

  const uint64_t start_ms = get_ticks_ms();

  bool is_running = true;

  while (is_running) {
    while (XPending(display) > 0) {
      XNextEvent(display, &event);

      switch (event.type) {

      case ClientMessage: {
        if ((Atom)event.xclient.data.l[0] == wm_delete_window) {
          is_running = false;
        }
        break;
      }
      }
    }

    animation_draw(image, get_ticks_ms() - start_ms);

    XPutImage(display, window, gc, image, 0, 0, 0, 0, WINDOW_WIDTH,
              WINDOW_HEIGHT);
    XFlush(display);
  }

cleanup:
  if (image) {
    XDestroyImage(image);
  }
  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}
