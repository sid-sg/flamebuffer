#include "animation.h"
#include "common.h"

void animation_draw(uint32_t *pixels, uint64_t elapsed_ms) {
  for (int y = 0; y < WINDOW_HEIGHT; y++) {
    const int intensity = y * FIRE_PALETTE_SIZE / WINDOW_HEIGHT;

    for (int x = 0; x < WINDOW_WIDTH; x++) {
      pixels[y * WINDOW_HEIGHT + x] = fire_palette[intensity];
    }
  }
}
