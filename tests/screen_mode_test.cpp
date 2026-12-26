// Host test for blit::Resolution: what a game gets when it asks for a size.
#include "engine/api_private.hpp"
#include "engine/engine.hpp"

#include <cstdio>
#include <cstdint>

using namespace blit;

static int failures = 0;

static void check(bool ok, const char *what) {
  if(!ok) {
    std::printf("FAIL %s\n", what);
    failures++;
  }
}

// a stand-in for a device with a 128x128 default and a given largest size
static Size device_max;
static uint8_t pixels[640 * 480 * 3];

static bool fake_set_screen_mode_format(ScreenMode mode, SurfaceTemplate &t) {
  t.data = pixels;
  if(t.format == (PixelFormat)-1)
    t.format = PixelFormat::RGB565;
  if(t.bounds.empty())
    t.bounds = Size(128, 128);
  if(mode == ScreenMode::lores)
    t.bounds /= 2;
  return t.bounds.w <= device_max.w && t.bounds.h <= device_max.h;
}

static APIConst fake_api{};
static APIData fake_api_data;
namespace blit {
  const APIConst &api = fake_api;
  APIData &api_data = fake_api_data;
}

int main() {
  fake_api.set_screen_mode_format = fake_set_screen_mode_format;

  static_assert(resolution_size(Resolution::r240x136).w == 240);
  static_assert(resolution_size(Resolution::r240x136).h == 136);

  device_max = Size(640, 480);
  check(set_screen_mode(Resolution::r160x120), "160x120 is accepted");
  check(screen.bounds == Size(160, 120), "160x120 gives a 160x120 screen");
  check(set_screen_mode(Resolution::r640x480), "640x480 is accepted");
  check(screen.bounds == Size(640, 480), "640x480 gives a 640x480 screen");
  check(set_screen_mode(Resolution::r64x64), "64x64 is accepted");
  check(screen.bounds == Size(64, 64), "64x64 gives a 64x64 screen, not 32x32");
  check(set_screen_mode(Resolution::r128x128, PixelFormat::P) && screen.format == PixelFormat::P, "the pixel format is passed on");

  // the console's 2.0" screen: too big a size falls back to hires
  device_max = Size(320, 240);
  check(!set_screen_mode(Resolution::r640x360), "640x360 is refused");
  check(screen.bounds == Size(128, 128), "a refused size falls back to 128x128");

  if(!failures)
    std::puts("screen_mode_test: ok");
  return failures != 0;
}
