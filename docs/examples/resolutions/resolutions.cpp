// Resolutions: try every screen size a game can pick.
// Left and right change the size. X goes back to 128x128.
#include "32blit.hpp"

using namespace blit;

struct Choice {
  Resolution resolution;
  const char *name;
};

const Choice choices[]{
  {Resolution::r64x64,   "Minicube64"},
  {Resolution::r128x64,  "Octo"},
  {Resolution::r128x128, "PICO-8"},
  {Resolution::r160x90,  "Picotron"},
  {Resolution::r160x96,  "PS-8-32m"},
  {Resolution::r160x120, "MakeCode Arcade"},
  {Resolution::r160x128, "LowRes NX"},
  {Resolution::r160x144, "Game Boy"},
  {Resolution::r160x160, "WASM-4"},
  {Resolution::r192x128, "LIKO-12"},
  {Resolution::r240x135, "Picotron"},
  {Resolution::r240x136, "TIC-80"},
  {Resolution::r240x160, "Leikr"},
  {Resolution::r256x192, "ZX Spectrum"},
  {Resolution::r256x224, "RICO-16"},
  {Resolution::r256x240, "Pixel Vision 8"},
  {Resolution::r280x160, "Riko4"},
  {Resolution::r320x180, "RICO-16 wide"},
  {Resolution::r320x200, "MEG-4"},
  {Resolution::r320x224, "Hybrix"},
  {Resolution::r320x240, "MicroW8"},
  {Resolution::r256x256, "Pyxel"},
  {Resolution::r320x256, "DX8"},
  {Resolution::r384x216, "Prism-384"},
  {Resolution::r384x224, "quadplay"},
  {Resolution::r400x240, "Nibble"},
  {Resolution::r480x270, "Picotron"},
  {Resolution::r640x360, "Vircon32"},
  {Resolution::r640x400, "MEG-4"},
  {Resolution::r640x480, "DreamBox3D"},
};
const int num_choices = std::size(choices);

int current = 2;
bool supported = true;

void choose(int index) {
  current = (index + num_choices) % num_choices;

  // false: this device can't show it, and the screen is 128x128 now
  supported = set_screen_mode(choices[current].resolution);
}

void init() {
  choose(current);
}

void update(uint32_t time) {
  if(buttons.pressed & Button::DPAD_RIGHT)
    choose(current + 1);
  if(buttons.pressed & Button::DPAD_LEFT)
    choose(current - 1);
  if(buttons.pressed & Button::X)
    choose(2);
}

void render(uint32_t time) {
  const Size size = screen.bounds;

  // 8x8 tiles, to see how much fits on the screen
  for(int y = 0; y < size.h; y += 8) {
    for(int x = 0; x < size.w; x += 8) {
      screen.pen = ((x ^ y) & 8) ? Pen(26, 28, 44) : Pen(41, 54, 111);
      screen.rectangle(Rect(x, y, 8, 8));
    }
  }

  // a 1 pixel frame shows that no edge is cut off
  screen.pen = Pen(239, 125, 87);
  screen.h_span(Point(0, 0), size.w);
  screen.h_span(Point(0, size.h - 1), size.w);
  screen.v_span(Point(0, 0), size.h);
  screen.v_span(Point(size.w - 1, 0), size.h);

  // a ball that crosses the screen
  screen.pen = Pen(255, 205, 117);
  screen.circle(Point((time / 20) % size.w, size.h * 3 / 4), 5);

  const Size wanted = resolution_size(choices[current].resolution);
  const Point centre(size.w / 2, size.h / 2);

  screen.pen = Pen(244, 244, 244);
  screen.text(std::to_string(wanted.w) + "x" + std::to_string(wanted.h), minimal_font, centre - Vec2(0, 10), true, TextAlign::center_center);
  screen.text(choices[current].name, minimal_font, centre, true, TextAlign::center_center);
  if(!supported)
    screen.text("too big here", minimal_font, centre + Vec2(0, 10), true, TextAlign::center_center);
}
