#include <X11/X.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

unsigned char title_text[] = "flamebuffer";

enum { WIDTH = 320, HEIGHT = 240 };
enum { FIRE_WIDTH = WIDTH, FIRE_HEIGHT = HEIGHT, FIRE_PALETTE_SIZE = 37 };

constexpr int WINDOW_SCALE = 1;

static uint8_t fire_pixels[FIRE_WIDTH * FIRE_HEIGHT] = {0};

static constexpr uint32_t fire_palette[FIRE_PALETTE_SIZE] = {
    0x000000, 0x1F0707, 0x2F0F07, 0x470F07, 0x571707, 0x671F07, 0x771F07,
    0x8F2707, 0x9F2F07, 0xAF3F07, 0xBF4707, 0xC74707, 0xD74F07, 0xDF5707,
    0xDF5707, 0xD75F07, 0xD75F07, 0xD7670F, 0xD76F0F, 0xD7770F, 0xD77F0F,
    0xDF8717, 0xDF8F17, 0xDF971F, 0xE79F1F, 0xE7A727, 0xEFAF2F, 0xEFB737,
    0xF7BF3F, 0xF7C747, 0xF7CF57, 0xFFD767, 0xFFDF7F, 0xFFE79F, 0xFFEFBF,
    0xFFF7DF, 0xFFFFFF};

void fire_set_source(int intensity) {
  for (int x = 0; x < FIRE_WIDTH; x++) {
    fire_pixels[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = (uint8_t)intensity;
  }
}

void fire_update() {
  for (int y = 1; y < FIRE_HEIGHT; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      const int r = rand() % 4;
      const int dest_x = x + 1 - r;
      if (dest_x < 0 || dest_x >= FIRE_WIDTH) {
        continue;
      }

      const int source = y * FIRE_WIDTH + x;
      const int dest = (y - 1) * FIRE_WIDTH + dest_x;
      const int heat = fire_pixels[source];
      const int cooling = r % 2;

      fire_pixels[dest] = (uint8_t)(heat > cooling ? heat - cooling : 0);
    }
  }
}

void fire_render(XImage *image) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      uint8_t heat = fire_pixels[y * FIRE_WIDTH + x];
      uint32_t color = fire_palette[heat];

      XPutPixel(image, x, y, color);
    }
  }
}

void animation_draw(XImage *image) {
  int source_heat = FIRE_PALETTE_SIZE - 1;
  fire_set_source(source_heat);

  fire_update();

  fire_render(image);
}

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

  XMapWindow(display, window);

  XSelectInput(display, window, KeyPressMask);

  int screen = DefaultScreen(display);
  Visual *visual = DefaultVisual(display, screen);
  int depth = DefaultDepth(display, screen);

  const int bytes_per_line = FIRE_WIDTH * 4;

  XImage *image =
      XCreateImage(display, visual, (unsigned int)depth, ZPixmap, 0, nullptr,
                   FIRE_WIDTH, FIRE_HEIGHT, 32, bytes_per_line);
  if (!image) {
    fprintf(stderr, "Could not create XImage\n");
    goto cleanup;
  }

  image->data = calloc(FIRE_HEIGHT, (size_t)bytes_per_line);
  if (!image->data) {
    fprintf(stderr, "Could not allocate image pixels\n");
    XDestroyImage(image);
    goto cleanup;
  }

  GC gc = DefaultGC(display, screen);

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
      case KeyPress: {
        printf("some key has been pressed\n");
        break;
      }
      }
    }

    animation_draw(image);

    XPutImage(display, window, gc, image, 0, 0, 0, 0, WIDTH, HEIGHT);
    XFlush(display);
  }

cleanup:
  XDestroyImage(image);
  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}
