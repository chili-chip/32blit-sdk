#include <algorithm>

#include "TouchLayout.hpp"
#include "engine/input.hpp"

namespace touch {
  using namespace blit;

  // Biggest whole-number scale that fits, so pixels stay square and sharp.
  // Falls back to 1 when even that does not fit (a tiny window).
  static int whole_scale(int space_w, int space_h, int game_w, int game_h) {
    return std::max(1, std::min(space_w / game_w, space_h / game_h));
  }

  // A, B, X, Y as a diamond like on the console: X top, Y left, A right, B bottom.
  static void place_diamond(Layout &l, int cx, int cy, int size) {
    int r = size * 15 / 100;
    int d = size * 27 / 100;

    l.keys[0] = {{cx + d, cy, r}, Button::A, "A"};
    l.keys[1] = {{cx, cy + d, r}, Button::B, "B"};
    l.keys[2] = {{cx, cy - d, r}, Button::X, "X"};
    l.keys[3] = {{cx - d, cy, r}, Button::Y, "Y"};
  }

  Layout make_layout(int win_w, int win_h, int game_w, int game_h) {
    Layout l{};

    if(win_h >= win_w) {
      // Upright: the screen fills the top part, controls go below it.
      int top_h = win_h * 55 / 100;
      int scale = whole_scale(win_w, top_h, game_w, game_h);
      l.screen = {(win_w - game_w * scale) / 2, 0, game_w * scale, game_h * scale};
      l.screen.y = std::max(0, (top_h - l.screen.h) / 2);

      int pad_top = std::max(top_h, l.screen.y + l.screen.h);
      int pad_h = win_h - pad_top;
      int size = std::min(win_w / 2, pad_h * 3 / 4); // one control cluster
      int cy = pad_top + pad_h * 2 / 5;

      l.dpad = {win_w / 4, cy, size * 2 / 5};
      place_diamond(l, win_w * 3 / 4, cy, size);

      int sr = size / 12;
      int sy = std::min(win_h - sr - 1, cy + size * 3 / 5);
      l.keys[4] = {{win_w / 3, sy, sr}, Button::HOME, "SELECT"};
      l.keys[5] = {{win_w * 2 / 3, sy, sr}, Button::MENU, "START"};
    } else {
      // On its side: the screen in the middle, controls at the sides.
      int scale = whole_scale(win_w * 3 / 5, win_h, game_w, game_h);
      l.screen = {(win_w - game_w * scale) / 2, (win_h - game_h * scale) / 2, game_w * scale, game_h * scale};

      int side_w = l.screen.x;
      int size = std::min(side_w, win_h / 2);
      int cy = win_h * 11 / 20;

      l.dpad = {side_w / 2, cy, size * 2 / 5};
      place_diamond(l, win_w - side_w / 2, cy, size);

      int sr = size / 12;
      int sy = win_h - sr * 3;
      l.keys[4] = {{side_w / 2, sy, sr}, Button::HOME, "SELECT"};
      l.keys[5] = {{win_w - side_w / 2, sy, sr}, Button::MENU, "START"};
    }

    return l;
  }

  static bool within(const Circle &c, int x, int y, int r) {
    int dx = x - c.x, dy = y - c.y;
    return dx * dx + dy * dy <= r * r;
  }

  uint32_t buttons_at(const Layout &l, int x, int y) {
    // Keys get a bit of slack around them, thumbs are not precise.
    for(auto &k : l.keys) {
      if(within(k, x, y, k.r * 13 / 10))
        return k.button;
    }

    // The d-pad: eight directions, a small dead zone in the middle, and
    // slack past the edge so a sliding thumb does not drop out.
    const auto &d = l.dpad;
    if(!within(d, x, y, d.r * 3 / 2) || within(d, x, y, d.r / 5))
      return 0;

    int dx = x - d.x, dy = y - d.y;
    int adx = dx < 0 ? -dx : dx, ady = dy < 0 ? -dy : dy;
    uint32_t b = 0;

    // within 22.5 degrees of an axis counts as that direction only
    // (tan 22.5 is about 0.414, so compare against 41/100)
    if(adx * 100 > ady * 41)
      b |= dx < 0 ? Button::DPAD_LEFT : Button::DPAD_RIGHT;
    if(ady * 100 > adx * 41)
      b |= dy < 0 ? Button::DPAD_UP : Button::DPAD_DOWN;

    return b;
  }
}
