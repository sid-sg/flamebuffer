#include <stdio.h>
#include <wayland-client.h>

int main() {
  struct wl_display *display = wl_display_connect(nullptr);
  if (!display) {
    fprintf(stderr, "Failed to connect to Wayland display.\n");
    return 1;
  }
  fprintf(stderr, "Connection established!\n");

  goto cleanup;

cleanup:
  wl_display_disconnect(display);
  return 0;
}
