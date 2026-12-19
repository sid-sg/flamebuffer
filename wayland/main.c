#include <stdio.h>
#include <wayland-client-core.h>
#include <wayland-client.h>

static void registry_handle_global(void *data, struct wl_registry *registry,
                                   uint32_t name, const char *interface,
                                   uint32_t version) {
  printf("interface: '%s', version: %d, name: %d\n", interface, version, name);
}

static void registry_handle_global_remove(void *data,
                                          struct wl_registry *registry,
                                          uint32_t name) {
  // This space deliberately left blank
}

static const struct wl_registry_listener registry_listener = {
    .global = registry_handle_global,
    .global_remove = registry_handle_global_remove,
};

int main() {
  struct wl_display *display = wl_display_connect(nullptr);
  if (!display) {
    fprintf(stderr, "Failed to connect to Wayland display.\n");
    return 1;
  }
  fprintf(stderr, "Connection established!\n");

  struct wl_registry *registry = wl_display_get_registry(display);
  if (!registry) {
    fprintf(stderr, "Failed to get registry.\n");
    wl_display_disconnect(display);
    return 1;
  }

  wl_registry_add_listener(registry, &registry_listener, nullptr);
  wl_display_roundtrip(display);

  // while (wl_display_dispatch(display) != -1) {
  //   /* This space deliberately left blank */
  // }

  goto cleanup;

cleanup:
  wl_display_disconnect(display);
  return 0;
}
