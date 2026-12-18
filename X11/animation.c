#include "animation.h"

#include <X11/Xutil.h>
#include <stdlib.h>

static uint8_t fire_pixels[FIRE_WIDTH * FIRE_HEIGHT] = {0};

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

/* Derivation of nearest-neighbor formulas

 x_source: original image x-axis
 x_destination: scaled image x-axis

 scale_factor: new_dimension / original_dimension (like 2x, 3x)
 scale_factor = width_destination / width_source
 inverse_scale_factor = width_source / width_destination


 x_source * scale_factor = x_destination
 x_source = x_destination / scale_factor
 x_source = x_destination * inverse_scale_factor
 x_source = x_destinaiton * width_source / width_destination

 similarly,
 y_source = y_destinaiton * height_source / height_destination
 */
void fire_render(XImage *image) {
  for (int dst_y = 0; dst_y < image->height; dst_y++) {
    const int src_y = dst_y * FIRE_HEIGHT / image->height;

    for (int dst_x = 0; dst_x < image->width; dst_x++) {
      const int src_x = dst_x * FIRE_WIDTH / image->width;

      const uint8_t heat = fire_pixels[src_y * FIRE_WIDTH + src_x];

      XPutPixel(image, dst_x, dst_y, fire_palette[heat]);
    }
  }
}

void animation_draw(XImage *image, uint64_t elapsed_ms) {
  constexpr uint64_t RISE_INTERVAL_MS = 24;
  constexpr uint64_t HOLD_INTERVAL_MS = 16;
  constexpr uint64_t FADE_INTERVAL_MS = 25;
  constexpr uint64_t HOLD_START_MS = 3000;
  constexpr uint64_t FADE_START_MS = 7000;
  constexpr uint64_t MS_PER_FADE_STEP = 100;
  static uint64_t last_update_ms = 0;

  int source_heat = FIRE_PALETTE_SIZE - 1;
  uint64_t update_interval_ms = RISE_INTERVAL_MS;

  if (elapsed_ms >= FADE_START_MS) {
    update_interval_ms = FADE_INTERVAL_MS;
  } else if (elapsed_ms >= HOLD_START_MS) {
    update_interval_ms = HOLD_INTERVAL_MS;
  }

  // Fade the fire gradually
  if (elapsed_ms >= FADE_START_MS) {
    uint64_t fade_steps = (elapsed_ms - FADE_START_MS) / MS_PER_FADE_STEP;

    if (fade_steps >= FIRE_PALETTE_SIZE - 1) {
      source_heat = 0;
    } else {
      source_heat -= (int)fade_steps;
    }
  }

  fire_set_source(source_heat);

  if (elapsed_ms - last_update_ms >= update_interval_ms) {
    last_update_ms = elapsed_ms;
    fire_update();
  }

  fire_render(image);
}
