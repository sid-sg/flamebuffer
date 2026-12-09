#include "animation.h"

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

void animation_draw(uint32_t pixels[static WIDTH * HEIGHT],
                    uint64_t elapsed_ms) {

  for (int y = 0; y < FIRE_HEIGHT; y++) {
    const int intensity = y * FIRE_PALETTE_SIZE / FIRE_HEIGHT;

    for (int x = 0; x < FIRE_WIDTH; x++) {
      fire_pixels[FIRE_WIDTH * y + x] = (uint8_t)intensity;
      (void)put_pixel(pixels, x, y, fire_palette[intensity]);
    }
  }
}
