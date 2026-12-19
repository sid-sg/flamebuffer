#include "shm.h"

#include <stdio.h>
#include <string.h>
#include <wayland-client.h>

struct client_state {
  /* Globals */
  struct wl_display *wl_display;
  struct wl_registry *wl_registry;
  struct wl_compositor *wl_compositor;
  struct wl_shm *wl_shm;

  /* Objects */
  struct wl_surface *wl_surface;
};

static void registry_global(void *data, struct wl_registry *wl_registry,
                            uint32_t name, const char *interface,
                            uint32_t version) {
  struct client_state *state = data;

  if (strcmp(interface, wl_compositor_interface.name) == 0) {

    constexpr uint32_t SUPPORTED_VERSION = 6;

    const uint32_t bind_version =
        version < SUPPORTED_VERSION ? version : SUPPORTED_VERSION;

    state->wl_compositor = wl_registry_bind(
        wl_registry, name, &wl_compositor_interface, bind_version);

  } else if (strcmp(interface, wl_shm_interface.name) == 0) {

    constexpr uint32_t SUPPORTED_VERSION = 2;

    const uint32_t bind_version =
        version < SUPPORTED_VERSION ? version : SUPPORTED_VERSION;

    state->wl_shm =
        wl_registry_bind(wl_registry, name, &wl_shm_interface, bind_version);
  }
}

static void registry_global_remove(void *data, struct wl_registry *wl_registry,
                                   uint32_t name) {
  // This space deliberately left blank
}

static const struct wl_registry_listener wl_registry_listener = {
    .global = registry_global,
    .global_remove = registry_global_remove,
};

int main() {
  struct client_state state = {0};

  state.wl_display = wl_display_connect(nullptr);
  if (!state.wl_display) {
    fprintf(stderr, "Failed to connect to Wayland display.\n");
    return 1;
  }

  state.wl_registry = wl_display_get_registry(state.wl_display);
  if (!state.wl_registry) {
    fprintf(stderr, "Failed to get registry.\n");
    wl_display_disconnect(state.wl_display);
    return 1;
  }

  wl_registry_add_listener(state.wl_registry, &wl_registry_listener, &state);

  wl_display_roundtrip(state.wl_display);

  state.wl_surface = wl_compositor_create_surface(state.wl_compositor);

  while (wl_display_dispatch(state.wl_display) != -1) {
    /* This space deliberately left blank */
  }

  goto cleanup;

cleanup:
  wl_display_disconnect(state.wl_display);
  return 0;
}
