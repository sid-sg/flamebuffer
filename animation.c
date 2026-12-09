#include "animation.h"
#include <stdint.h>
#include <stdlib.h>

static bool put_pixel(uint32_t *pixels, int x, int y, uint32_t color) {
  if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) {
    return false;
  }

  pixels[y * WIDTH + x] = color;
  return true;
}

static void clear(uint32_t *pixels, uint32_t color) {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    pixels[i] = color;
  }
}

void animation_init(void) {
  for (int x = 0; x < FIRE_WIDTH; x++) {
    fire_pixels[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = FIRE_PALETTE_SIZE - 1;
  }
}

void animation_draw(uint32_t pixels[static WIDTH * HEIGHT],
                    uint64_t elapsed_ms) {

  // update fire
    for (int y = 0; y < FIRE_HEIGHT - 1; y++) {
      for (int x = 0; x < FIRE_WIDTH; x++) {
        const int current = y * FIRE_WIDTH + x;
        const int below = (y + 1) * FIRE_WIDTH + x;
        uint8_t cooling = (uint8_t)rand()%2;

        fire_pixels[current] = (fire_pixels[below] > 0) ? fire_pixels[below] - cooling : 0;
      }
    }

  // render fire
  for (int y = 0; y < FIRE_HEIGHT; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      uint8_t intensity = fire_pixels[y * FIRE_WIDTH + x];
      put_pixel(pixels, x, y, fire_palette[intensity]);
    }
  }
}
