// Host test for 32blit-pico/framebuffer.cpp: which memory a screen mode gets.
#include "framebuffer.hpp"
#include "engine/api_private.hpp"
#include "engine/engine.hpp"

#include <cstdio>

using namespace blit;

static int failures = 0;

static void check(bool ok, const char *what) {
  if(!ok) {
    std::printf("FAIL %s\n", what);
    failures++;
  }
}

// what the loader was given
static uint8_t *fb = nullptr;
static uint32_t fb_size = 0;
static Size fb_bounds, device_max;

static void fake_set_framebuffer(uint8_t *data, uint32_t max_size, Size max_bounds) {
  fb = data;
  fb_size = max_size;
  fb_bounds = max_bounds;
}

static bool fake_set_screen_mode_format(ScreenMode mode, SurfaceTemplate &t) {
  if(t.bounds.empty())
    t.bounds = Size(128, 128);
  if(mode == ScreenMode::lores)
    t.bounds /= 2;
  t.data = fb;
  return t.bounds.w <= device_max.w && t.bounds.h <= device_max.h
      && t.bounds.w <= fb_bounds.w && t.bounds.h <= fb_bounds.h
      && uint32_t(t.bounds.area()) * 2 <= fb_size;
}

static APIConst fake_api{};
static APIData fake_api_data;
namespace blit {
  const APIConst &api = fake_api;
  APIData &api_data = fake_api_data;
}

static bool set(ScreenMode mode, Size bounds) {
  SurfaceTemplate t{};
  t.format = (PixelFormat)-1;
  t.bounds = bounds;
  return set_screen_mode_framebuffer(mode, t);
}

int main() {
  fake_api.set_screen_mode_format = fake_set_screen_mode_format;
  fake_api.set_framebuffer = fake_set_framebuffer;
  auto normal = reinterpret_cast<uint8_t *>(default_framebuffer);

  device_max = Size(320, 240);
  check(set(ScreenMode::lores, {0, 0}) && fb == normal, "lores uses the normal framebuffer");
  check(set(ScreenMode::hires, {0, 0}) && fb == normal, "hires uses the normal framebuffer");
  check(set(ScreenMode::hires, {128, 64}) && fb == normal, "a small size uses the normal framebuffer");

  check(set(ScreenMode::hires, {160, 120}) && fb != normal, "160x120 gets its own framebuffer");
  check(fb_size == 160 * 120 * 2 * 2, "160x120 is double buffered");
  check(set(ScreenMode::hires, {240, 160}) && fb_size == 240 * 160 * 2 * 2, "240x160 is double buffered");
  check(set(ScreenMode::hires, {320, 240}) && fb_size == 320 * 240 * 2, "320x240 is single buffered");

  auto big = fb;
  check(!set(ScreenMode::hires, {640, 360}), "640x360 is refused");
  check(fb == big && fb_bounds == Size(320, 240), "a refused size leaves the framebuffer as it was");

  check(set(ScreenMode::hires, {0, 0}) && fb == normal, "back to hires, back to the normal framebuffer");

  // the small screens
  device_max = Size(128, 128);
  check(!set(ScreenMode::hires, {160, 120}) && fb == normal, "160x120 is refused on a 128x128 screen");

  if(!failures)
    std::puts("framebuffer_test: ok");
  return failures != 0;
}
