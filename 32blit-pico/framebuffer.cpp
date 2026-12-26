#include "framebuffer.hpp"

#if !defined(BUILD_LOADER) && !defined(BLIT_BOARD_PIMORONI_PICOVISION)

#include <stdlib.h>

using namespace blit;

#ifndef BLIT_PICO_STANDALONE
[[gnu::section(".uninitialized_data.framebuffer")]]
#endif
uint16_t default_framebuffer[FRAMEBUFFER_SIZE];

// Two frames when they fit in this, otherwise one: 320x240 takes 150 KB, not 300.
static constexpr uint32_t max_heap_framebuffer = 160 * 1024;

static uint8_t *heap_framebuffer = nullptr;
static uint32_t heap_framebuffer_size = 0;
static Size heap_framebuffer_bounds;

static void use_framebuffer(uint8_t *heap, uint32_t size, Size bounds) {
  if(heap)
    api.set_framebuffer(heap, size, bounds);
  else
    init_framebuffer();
}

void init_framebuffer() {
  api.set_framebuffer(reinterpret_cast<uint8_t *>(default_framebuffer), sizeof(default_framebuffer), {DISPLAY_WIDTH, DISPLAY_HEIGHT});
}

bool set_screen_mode_framebuffer(ScreenMode mode, SurfaceTemplate &surf) {
  uint8_t *heap = nullptr;
  uint32_t size = 0;
  const Size bounds = surf.bounds;

  if(bounds.w > DISPLAY_WIDTH || bounds.h > DISPLAY_HEIGHT) {
    // 16 bits per pixel is the most a display driver takes
    uint32_t frame_size = (uint32_t(bounds.area()) * 2 + 7) & ~7u;
    size = frame_size * 2 <= max_heap_framebuffer ? frame_size * 2 : frame_size;

    if(size > max_heap_framebuffer)
      return false;

    // unlike malloc, this returns null when it is out of memory (the Pico SDK's malloc stops the game)
    heap = static_cast<uint8_t *>(aligned_alloc(8, size));
    if(!heap)
      return false;
  }

  use_framebuffer(heap, size, bounds);

  if(!api.set_screen_mode_format(mode, surf)) {
    use_framebuffer(heap_framebuffer, heap_framebuffer_size, heap_framebuffer_bounds);
    free(heap);
    return false;
  }

  free(heap_framebuffer);
  heap_framebuffer = heap;
  heap_framebuffer_size = size;
  heap_framebuffer_bounds = bounds;
  return true;
}

#endif
