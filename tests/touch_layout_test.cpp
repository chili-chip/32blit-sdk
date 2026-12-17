// Host test for the Android touch controls: where they go and what a touch presses.
#include "TouchLayout.hpp"
#include "engine/input.hpp"

#include <cstdio>

using namespace blit;

static int failures = 0;

static void check(bool ok, const char *what) {
  if(!ok) {
    std::printf("FAIL %s\n", what);
    failures++;
  }
}

static bool inside(const touch::Rect &outer, int x, int y) {
  return x >= outer.x && y >= outer.y && x < outer.x + outer.w && y < outer.y + outer.h;
}

static void check_layout(const touch::Layout &l, int win_w, int win_h, const char *name) {
  std::printf("%s: screen %d,%d %dx%d\n", name, l.screen.x, l.screen.y, l.screen.w, l.screen.h);

  // the game screen keeps whole pixels and fits the window
  check(l.screen.w % 128 == 0 && l.screen.w == l.screen.h, "screen scale is a whole number");
  check(l.screen.x >= 0 && l.screen.y >= 0 && l.screen.x + l.screen.w <= win_w && l.screen.y + l.screen.h <= win_h, "screen fits the window");

  // a touch on the game screen presses nothing
  check(touch::buttons_at(l, l.screen.x + l.screen.w / 2, l.screen.y + l.screen.h / 2) == 0, "screen centre presses nothing");

  // every key presses its own button at its centre
  for(auto &k : l.keys)
    check(touch::buttons_at(l, k.x, k.y) == k.button, "key centre presses its button");

  // keys stay inside the window and off the screen
  for(auto &k : l.keys) {
    check(k.x - k.r >= 0 && k.x + k.r <= win_w && k.y - k.r >= 0 && k.y + k.r <= win_h, "key inside the window");
    check(!inside(l.screen, k.x, k.y), "key off the screen");
  }

  // the d-pad
  int cx = l.dpad.x, cy = l.dpad.y, r = l.dpad.r;
  check(!inside(l.screen, cx, cy), "d-pad off the screen");
  check(touch::buttons_at(l, cx, cy) == 0, "d-pad centre is a dead zone");
  check(touch::buttons_at(l, cx - r * 3 / 4, cy) == DPAD_LEFT, "d-pad left");
  check(touch::buttons_at(l, cx + r * 3 / 4, cy) == DPAD_RIGHT, "d-pad right");
  check(touch::buttons_at(l, cx, cy - r * 3 / 4) == DPAD_UP, "d-pad up");
  check(touch::buttons_at(l, cx, cy + r * 3 / 4) == DPAD_DOWN, "d-pad down");
  check(touch::buttons_at(l, cx + r / 2, cy + r / 2) == (DPAD_RIGHT | DPAD_DOWN), "d-pad diagonal");
  check(touch::buttons_at(l, cx + r * 11 / 10, cy) == DPAD_RIGHT, "a thumb just past the d-pad edge still counts");
}

int main() {
  // a phone held upright: screen on top, controls below
  auto portrait = touch::make_layout(1080, 2340, 128, 128);
  check_layout(portrait, 1080, 2340, "portrait");
  check(portrait.dpad.y > portrait.screen.y + portrait.screen.h, "portrait: d-pad below the screen");
  check(portrait.dpad.x < 1080 / 2, "portrait: d-pad on the left");

  // a phone on its side: screen in the middle, controls at the sides
  auto landscape = touch::make_layout(2340, 1080, 128, 128);
  check_layout(landscape, 2340, 1080, "landscape");
  check(landscape.dpad.x < landscape.screen.x, "landscape: d-pad left of the screen");

  // the A/B/X/Y diamond matches the console
  auto &k = portrait.keys;
  auto key = [&](uint32_t b) { for(auto &kk : k) if(kk.button == b) return kk; return k[0]; };
  check(key(A).x > key(Y).x, "A right of Y");
  check(key(B).y > key(X).y, "B below X");

  // lo-res games (64x64 in a 128x128 game) still get whole pixels
  auto lores = touch::make_layout(1080, 2340, 64, 64);
  check(lores.screen.w % 64 == 0, "lo-res scale is a whole number");

  // a tiny window still gets a screen
  auto tiny = touch::make_layout(100, 100, 128, 128);
  check(tiny.screen.w > 0 && tiny.screen.h > 0, "tiny window has a screen");

  std::printf(failures ? "touch_layout: %d failed\n" : "touch_layout: ok\n", failures);
  return failures ? 1 : 0;
}
