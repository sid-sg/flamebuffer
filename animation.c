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

void animation_draw(uint32_t pixels[static WIDTH * HEIGHT], uint64_t elapsed_ms) {
  // Move one column every 18 ms and wrap to column 0 at the right edge.
  constexpr uint64_t MS_PER_PIXEL = 18;
  const uint64_t steps = elapsed_ms / MS_PER_PIXEL;
  const int x = (steps % WIDTH);
  const int y = HEIGHT / 2;

  clear(pixels, 0x000000u);
  (void)put_pixel(pixels, x, y, 0xEE4B2Bu);
}
