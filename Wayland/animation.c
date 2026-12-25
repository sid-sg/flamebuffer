#include "animation.h"
#include "common.h"
#include <stdint.h>

static uint8_t fire_pixels[FIRE_WIDTH * FIRE_HEIGHT] = {0};

void fire_set_source(int intensity) {
  for (int x = 0; x < FIRE_WIDTH; x++) {
    fire_pixels[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = (uint8_t)intensity;
  }
}

void fire_render(uint32_t *pixels) {
  for (int dst_y = 0; dst_y < WINDOW_HEIGHT; dst_y++) {
    const int src_y = dst_y * FIRE_HEIGHT / WINDOW_HEIGHT;

    for (int dst_x = 0; dst_x < WINDOW_WIDTH; dst_x++) {
      const int src_x = dst_x * FIRE_WIDTH / WINDOW_WIDTH;

      const uint8_t heat = fire_pixels[src_y * FIRE_WIDTH + src_x];

      pixels[dst_y * WINDOW_WIDTH + dst_x] = fire_palette[heat];
    }
  }
}

void animation_draw(uint32_t *pixels, uint64_t elapsed_ms) {

  for (int y = 0; y < FIRE_HEIGHT; y++) {
    const uint8_t intensity =
        (uint8_t)(y * (FIRE_PALETTE_SIZE - 1) / (FIRE_HEIGHT - 1));

    for (int x = 0; x < FIRE_WIDTH; x++) {
      fire_pixels[y * FIRE_WIDTH + x] = intensity;
    }
  }

  fire_render(pixels);
}
