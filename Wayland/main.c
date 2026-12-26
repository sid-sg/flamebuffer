#define _POSIX_C_SOURCE 200809L

#include "animation.h"
#include "common.h"
#include "shm.h"
#include "xdg-shell-client-protocol.h"

#include <linux/input-event-codes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#include <wayland-client.h>

uint64_t get_ticks_ms() {
  struct timespec ts;
  if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
    perror("clock_gettime");
    exit(EXIT_FAILURE);
  }
  return (uint64_t)ts.tv_sec * 1000 + (uint64_t)ts.tv_nsec / 1000000;
}

struct framebuffer {
  struct wl_buffer *wl_buffer;
  uint32_t *pixels;
  size_t size;
};

struct client_state {
  /* Globals */
  struct wl_display *wl_display;
  struct wl_registry *wl_registry;
  struct wl_compositor *wl_compositor;
  struct wl_shm *wl_shm;
  struct xdg_wm_base *xdg_wm_base;
  struct wl_seat *wl_seat;

  /* Objects */
  struct wl_surface *wl_surface;
  struct xdg_surface *xdg_surface;
  struct xdg_toplevel *xdg_toplevel;
  struct wl_pointer *wl_pointer;

  /* Other */
  uint64_t start_ms;
  bool is_running;
  uint32_t pointer_serial;
};

static void wl_buffer_release(void *data, struct wl_buffer *wl_buffer) {
  /* Sent by the compositor when it's no longer using this buffer */
  struct framebuffer *framebuffer = data;

  wl_buffer_destroy(wl_buffer);
  munmap(framebuffer->pixels, framebuffer->size);
  free(framebuffer);
}

static const struct wl_buffer_listener wl_buffer_listener = {
    .release = wl_buffer_release,
};

static struct wl_buffer *draw_frame(struct client_state *state,
                                    uint64_t elapsed_ms) {
  const int stride = WINDOW_WIDTH * 4;
  const int size = stride * WINDOW_HEIGHT;

  int fd = allocate_shm_file((size_t)size);
  if (fd == -1) {
    return nullptr;
  }

  // client-side mmap
  uint32_t *data =
      mmap(nullptr, (size_t)size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (data == MAP_FAILED) {
    close(fd);
    return nullptr;
  }

  // compositor-side mmap
  struct wl_shm_pool *pool = wl_shm_create_pool(state->wl_shm, fd, size);
  if (!pool) {
    close(fd);
    munmap(data, (size_t)size);
    return nullptr;
  }

  struct wl_buffer *buffer = wl_shm_pool_create_buffer(
      pool, 0, WINDOW_WIDTH, WINDOW_HEIGHT, stride, WL_SHM_FORMAT_XRGB8888);

  wl_shm_pool_destroy(pool);
  close(fd);

  if (!buffer) {
    munmap(data, (size_t)size);
    return nullptr;
  }

  struct framebuffer *framebuffer = malloc(sizeof *framebuffer);
  if (!framebuffer) {
    wl_buffer_destroy(buffer);
    munmap(data, (size_t)size);
    return nullptr;
  }

  framebuffer->wl_buffer = buffer;
  framebuffer->pixels = data;
  framebuffer->size = (size_t)size;

  animation_draw(data, elapsed_ms);

  if (wl_buffer_add_listener(buffer, &wl_buffer_listener, framebuffer) < 0) {
    wl_buffer_destroy(buffer);
    munmap(data, (size_t)size);
    free(framebuffer);
    return nullptr;
  }

  return buffer;
}

static void xdg_surface_configure(void *data, struct xdg_surface *xdg_surface,
                                  uint32_t serial) {
  struct client_state *state = data;
  xdg_surface_ack_configure(xdg_surface, serial);

  const uint64_t elapsed_ms = get_ticks_ms() - state->start_ms;
  struct wl_buffer *buffer = draw_frame(state, elapsed_ms);
  if (!buffer) {
    fprintf(stderr, "Failed to create frame buffer.\n");
    return;
  }

  wl_surface_attach(state->wl_surface, buffer, 0, 0);
  wl_surface_commit(state->wl_surface);
}

static const struct xdg_surface_listener xdg_surface_listener = {
    .configure = xdg_surface_configure,
};

static void xdg_toplevel_configure(void *, struct xdg_toplevel *, int32_t,
                                   int32_t, struct wl_array *) {}

static void xdg_toplevel_close(void *data, struct xdg_toplevel *) {
  struct client_state *state = data;
  state->is_running = false;
}

static void xdg_toplevel_configure_bounds(void *, struct xdg_toplevel *,
                                          int32_t, int32_t) {}

static void xdg_toplevel_wm_capabilities(void *, struct xdg_toplevel *,
                                         struct wl_array *) {}

static const struct xdg_toplevel_listener xdg_toplevel_listener = {
    .configure = xdg_toplevel_configure,
    .close = xdg_toplevel_close,
    .configure_bounds = xdg_toplevel_configure_bounds,
    .wm_capabilities = xdg_toplevel_wm_capabilities,
};

static void wm_base_ping(void *, struct xdg_wm_base *wm_base, uint32_t serial) {
  xdg_wm_base_pong(wm_base, serial);
}

static const struct xdg_wm_base_listener wm_base_listener = {
    .ping = wm_base_ping,
};

static void wl_pointer_enter(void *, struct wl_pointer *, uint32_t,
                             struct wl_surface *, wl_fixed_t, wl_fixed_t) {}

static void wl_pointer_leave(void *, struct wl_pointer *, uint32_t,
                             struct wl_surface *) {}

static void wl_pointer_motion(void *, struct wl_pointer *, uint32_t, wl_fixed_t,
                              wl_fixed_t) {}

static void wl_pointer_button(void *data, struct wl_pointer *, uint32_t serial,
                              uint32_t, uint32_t button, uint32_t state) {

  struct client_state *client_state = data;
  if (button == BTN_LEFT && state == WL_POINTER_BUTTON_STATE_PRESSED) {

    xdg_toplevel_move(client_state->xdg_toplevel, client_state->wl_seat,
                      serial);
  }
}

static void wl_pointer_axis(void *, struct wl_pointer *, uint32_t, uint32_t,
                            wl_fixed_t) {}

static void wl_pointer_axis_source(void *, struct wl_pointer *, uint32_t) {}

static void wl_pointer_axis_stop(void *, struct wl_pointer *, uint32_t,
                                 uint32_t) {}

static void wl_pointer_axis_discrete(void *, struct wl_pointer *, uint32_t,
                                     int32_t) {}

static void wl_pointer_frame(void *, struct wl_pointer *) {}

static const struct wl_pointer_listener wl_pointer_listener = {
    .enter = wl_pointer_enter,
    .leave = wl_pointer_leave,
    .motion = wl_pointer_motion,
    .button = wl_pointer_button,
    .axis = wl_pointer_axis,
    .frame = wl_pointer_frame,
    .axis_source = wl_pointer_axis_source,
    .axis_stop = wl_pointer_axis_stop,
    .axis_discrete = wl_pointer_axis_discrete,
};

static void wl_seat_capabilities(void *data, struct wl_seat *,
                                 uint32_t capabilities) {

  struct client_state *state = data;

  bool have_pointer = capabilities & WL_SEAT_CAPABILITY_POINTER;

  if (have_pointer && state->wl_pointer == nullptr) {
    state->wl_pointer = wl_seat_get_pointer(state->wl_seat);
    wl_pointer_add_listener(state->wl_pointer, &wl_pointer_listener, state);
  } else if (!have_pointer && state->wl_pointer != nullptr) {
    wl_pointer_release(state->wl_pointer);
    state->wl_pointer = NULL;
  }
}

static void wl_seat_name(void *, struct wl_seat *, const char *) {}

static const struct wl_seat_listener wl_seat_listener = {
    .capabilities = wl_seat_capabilities,
    .name = wl_seat_name,
};

static const struct wl_callback_listener wl_surface_frame_listener;

static void wl_surface_frame_done(void *data, struct wl_callback *cb,
                                  uint32_t) {
  struct client_state *state = data;

  /* Destroy this callback */
  wl_callback_destroy(cb);

  const uint64_t elapsed_ms = get_ticks_ms() - state->start_ms;

  /* Request another frame */
  cb = wl_surface_frame(state->wl_surface);
  if (!cb) {
    fprintf(stderr, "wl_surface_frame failed");
  }
  if (wl_callback_add_listener(cb, &wl_surface_frame_listener, state) < 0) {
    fprintf(stderr, "failed adding wl_callback listener");
  }

  struct wl_buffer *buffer = draw_frame(state, elapsed_ms);
  if (!buffer) {
    fprintf(stderr, "Failed to create frame buffer.\n");
    return;
  }

  /* Submit a frame for this event */
  wl_surface_attach(state->wl_surface, buffer, 0, 0);
  wl_surface_damage_buffer(state->wl_surface, 0, 0, INT32_MAX, INT32_MAX);
  wl_surface_commit(state->wl_surface);
}

static const struct wl_callback_listener wl_surface_frame_listener = {
    .done = wl_surface_frame_done,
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

  } else if (strcmp(interface, wl_seat_interface.name) == 0) {

    constexpr uint32_t SUPPORTED_VERSION = 10;
    const uint32_t bind_version =
        version < SUPPORTED_VERSION ? version : SUPPORTED_VERSION;

    state->wl_seat =
        wl_registry_bind(wl_registry, name, &wl_seat_interface, bind_version);
    wl_seat_add_listener(state->wl_seat, &wl_seat_listener, state);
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

  if (xdg_surface_add_listener(state.xdg_surface, &xdg_surface_listener,
                               &state) < 0) {
    fprintf(stderr, "Failed to add xdg_surface listener.\n");
    goto cleanup;
  }

  state.xdg_toplevel = xdg_surface_get_toplevel(state.xdg_surface);
  if (!state.xdg_toplevel) {
    fprintf(stderr, "Failed to create xdg_toplevel.\n");
    goto cleanup;
  }

  if (xdg_toplevel_add_listener(state.xdg_toplevel, &xdg_toplevel_listener,
                                &state) < 0) {
    fprintf(stderr, "Failed to add xdg_toplevel listener.\n");
    goto cleanup;
  }

  xdg_toplevel_set_title(state.xdg_toplevel, "flamebuffer");

  wl_surface_commit(state.wl_surface);

  struct wl_callback *cb = wl_surface_frame(state.wl_surface);
  wl_callback_add_listener(cb, &wl_surface_frame_listener, &state);

  state.is_running = true;
  state.start_ms = get_ticks_ms();

  while (state.is_running && wl_display_dispatch(state.wl_display) != -1) {
    /* This space deliberately left blank */
  }

cleanup:
  if (state.xdg_toplevel) {
    xdg_toplevel_destroy(state.xdg_toplevel);
  }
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
