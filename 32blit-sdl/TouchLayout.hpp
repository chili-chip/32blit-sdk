#pragma once
#include <cstdint>

// On-screen controls for touch screens (Android). Pure layout and hit tests,
// no SDL, so the host tests can check them.
namespace touch {
  struct Rect { int x, y, w, h; };

  // A round control: centre and radius in window pixels.
  struct Circle { int x, y, r; };

  struct Key : Circle {
    uint32_t button; // blit::Button
    const char *label;
  };

  struct Layout {
    Rect screen;   // where the game is drawn
    Circle dpad;
    Key keys[6];   // A, B, X, Y, Select (HOME), Start (MENU)
  };

  Layout make_layout(int win_w, int win_h, int game_w, int game_h);

  // The blit::Button bits a finger at (x, y) presses.
  uint32_t buttons_at(const Layout &layout, int x, int y);
}
