#include "shm.h"
#include "xdg-shell-client-protocol.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

struct client_state {
  /* Globals */
  struct wl_display *wl_display;
  struct wl_registry *wl_registry;
  struct wl_compositor *wl_compositor;
  struct wl_shm *wl_shm;
  struct xdg_wm_base *xdg_wm_base;

  /* Objects */
  struct wl_surface *wl_surface;
  struct xdg_surface *xdg_surface;
};

static void wm_base_ping(void *, struct xdg_wm_base *wm_base, uint32_t serial) {
  xdg_wm_base_pong(wm_base, serial);
}

static const struct xdg_wm_base_listener wm_base_listener = {
    .ping = wm_base_ping,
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

  } else if (strcmp(interface, xdg_wm_base_interface.name) == 0) {

    constexpr uint32_t SUPPORTED_VERSION = 7;

    const uint32_t bind_version =
        version < SUPPORTED_VERSION ? version : SUPPORTED_VERSION;

    state->xdg_wm_base = wl_registry_bind(wl_registry, name,
                                          &xdg_wm_base_interface, bind_version);
    if (state->xdg_wm_base &&
        xdg_wm_base_add_listener(state->xdg_wm_base, &wm_base_listener, state) <
            0) {
      fprintf(stderr, "Failed to add xdg_wm_base listener.\n");
      xdg_wm_base_destroy(state->xdg_wm_base);
      state->xdg_wm_base = nullptr;
    }
  }
}

static void registry_global_remove(void *, struct wl_registry *, uint32_t) {}

static const struct wl_registry_listener wl_registry_listener = {
    .global = registry_global,
    .global_remove = registry_global_remove,
};

int main() {
  struct client_state state = {0};
  int exit_code = EXIT_FAILURE;

  state.wl_display = wl_display_connect(nullptr);
  if (!state.wl_display) {
    fprintf(stderr, "Failed to create wl_display.\n");
    return EXIT_FAILURE;
  }

  state.wl_registry = wl_display_get_registry(state.wl_display);
  if (!state.wl_registry) {
    fprintf(stderr, "Failed to create wl_registry.\n");
    goto cleanup;
  }

  if (wl_registry_add_listener(state.wl_registry, &wl_registry_listener,
                               &state) < 0) {
    fprintf(stderr, "Failed to add registry listener.\n");
    goto cleanup;
  }

  if (wl_display_roundtrip(state.wl_display) < 0) {
    fprintf(stderr, "Failed to receive Wayland globals.\n");
    goto cleanup;
  }

  if (!state.wl_compositor || !state.wl_shm || !state.xdg_wm_base) {
    fprintf(stderr, "Required Wayland globals are unavailable.\n");
    goto cleanup;
  }

  state.wl_surface = wl_compositor_create_surface(state.wl_compositor);
  if (!state.wl_surface) {
    fprintf(stderr, "Failed to create wl_surface.\n");
    goto cleanup;
  }

  state.xdg_surface =
      xdg_wm_base_get_xdg_surface(state.xdg_wm_base, state.wl_surface);
  if (!state.xdg_surface) {
    fprintf(stderr, "Failed to create xdg_surface.\n");
    goto cleanup;
  }

  while (wl_display_dispatch(state.wl_display) != -1) {
    /* This space deliberately left blank */
  }

  fprintf(stderr, "Wayland event dispatch failed.\n");

cleanup:
  if (state.xdg_surface) {
    xdg_surface_destroy(state.xdg_surface);
  }
  if (state.wl_surface) {
    wl_surface_destroy(state.wl_surface);
  }
  if (state.xdg_wm_base) {
    xdg_wm_base_destroy(state.xdg_wm_base);
  }
  if (state.wl_shm) {
    wl_shm_destroy(state.wl_shm);
  }
  if (state.wl_compositor) {
    wl_compositor_destroy(state.wl_compositor);
  }
  if (state.wl_registry) {
    wl_registry_destroy(state.wl_registry);
  }
  wl_display_disconnect(state.wl_display);
  return exit_code;
}
