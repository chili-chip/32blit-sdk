// The console in a web page (emscripten builds only), see Web.hpp.
#include <algorithm>
#include <cstring>
#include <string>

#include <emscripten/emscripten.h>

#include "SDL.h"

#include "Web.hpp"
#include "Audio.hpp"
#include "UserCode.hpp"

#include "32blit.hpp"
#include "theme.hpp"

using namespace blit;

extern Audio *blit_audio;

// the page's side, all optional

EM_JS(bool, js_launch, (const char *path), {
  return Module.onLaunch ? !!Module.onLaunch(UTF8ToString(path)) : false;
});

// only a page that can go back to the OS takes over HOME (the usual web page doesn't)
EM_JS(bool, js_has_home, (), {
  return !!Module.onQuit;
});

EM_JS(void, js_quit, (), {
  if(Module.onQuit) Module.onQuit();
});

EM_JS(bool, js_get_settings, (uint8_t *brightness, uint8_t *volume, uint16_t *sleep_timeout), {
  var s = Module.settings;
  if(!s) return false;
  HEAPU8[brightness] = s.brightness;
  HEAPU8[volume] = s.volume;
  HEAPU16[sleep_timeout >> 1] = s.sleep_timeout || 0;
  return true;
});

EM_JS(void, js_set_settings, (int brightness, int volume, int sleep_timeout), {
  Module.settings = {brightness: brightness, volume: volume, sleep_timeout: sleep_timeout};
  if(Module.onSettings) Module.onSettings(Module.settings);
});

static SystemSettings settings;
static bool settings_loaded = false;

static void apply_volume() {
  blit::volume = settings.volume * 0xffff / 100;
}

static SystemSettings &current_settings() {
  if(!settings_loaded) {
    js_get_settings(&settings.brightness, &settings.volume, &settings.sleep_timeout);
    settings_loaded = true;
    apply_volume();
  }
  return settings;
}

// what the page reads to draw the screen: data, width, height, format, palette
extern "C" EMSCRIPTEN_KEEPALIVE const uint32_t *blit_web_screen() {
  static uint32_t info[5];
  info[0] = uint32_t(uintptr_t(screen.data));
  info[1] = screen.bounds.w;
  info[2] = screen.bounds.h;
  info[3] = uint32_t(screen.format);
  info[4] = uint32_t(uintptr_t(screen.palette));
  return info;
}

// the page calls this when the game the OS launched has quit
extern "C" EMSCRIPTEN_KEEPALIVE void blit_web_resume() {
  settings_loaded = false;
  current_settings(); // the game may have changed them
  api_data.tick_function_changed = true; // the paused time doesn't count
  emscripten_resume_main_loop();
}

bool web_launch(const char *path) {
  if(!js_launch(path))
    return false;

  // the OS waits while the game runs
  blit::volume = 0;
  emscripten_pause_main_loop();
  return true;
}

CanLaunchResult web_can_launch(const char *path) {
  std::string p(path);
  if(p.size() > 5 && p.compare(p.size() - 5, 5, ".blit") == 0)
    return CanLaunchResult::Success;
  return CanLaunchResult::UnknownType;
}

static bool quit_pending = false;

void web_exit(bool is_error) {
  if(js_has_home())
    quit_pending = true; // after this frame
}

// the page calls this when the console sleeps: it resets, so nothing saves
extern "C" EMSCRIPTEN_KEEPALIVE void blit_web_stop() {
  delete blit_audio;
  blit_audio = nullptr;
  emscripten_cancel_main_loop();
}

static void quit_now() {
  quit_pending = false;

  if(api_data.on_quit)
    api_data.on_quit(); // the game saves

  blit_web_stop();
  js_quit();
}

int web_get_battery_level() {
  return 100;
}

bool web_get_system_settings(SystemSettings &out) {
  out = current_settings();
  return true;
}

bool web_set_system_settings(const SystemSettings &in) {
  settings = in;
  settings_loaded = true;
  apply_volume();
  js_set_settings(settings.brightness, settings.volume, settings.sleep_timeout);
  return true;
}

bool web_get_system_info(SystemInfo &info) {
  info = SystemInfo();
  strncpy(info.firmware_version, "web", sizeof(info.firmware_version) - 1);
  info.hardware = HW_BRIGHTNESS;
  return true;
}

// the system menu, as on the console (32blit-pico/system_menu.cpp)

enum Item {
  Resume = 0,
  Volume,
  Brightness,
  Quit,
  ItemCount
};

static const int volume_step = 10;

static bool menu_open = false;
static bool resume_pending = false; // resume once all buttons are released
static int selected = Resume;
static uint32_t last_buttons = 0;
static bool dim_pending = false;

static bool is_launcher() {
  return strcmp(metadata_category, "launcher") == 0;
}

static void open_menu() {
  menu_open = true;
  resume_pending = false;
  selected = Resume;
  last_buttons = api_data.buttons;
  dim_pending = true;
  blit::volume = 0; // the game is paused, so is its sound
}

static void close_menu() {
  menu_open = false;
  resume_pending = false;
  api_data.tick_function_changed = true;
  apply_volume();
}

static uint32_t home_down_time = 0;
static bool home_held = false;

bool web_update_home(bool down, uint32_t time) {
  if(quit_pending) {
    quit_now();
    return false;
  }

  // the OS uses HOME itself, as on the console
  if(is_launcher() || !js_has_home())
    return true;

  if(down && !home_held) {
    home_held = true;
    home_down_time = time;
  } else if(down && home_held && home_down_time && time - home_down_time >= 1000) {
    home_down_time = 0; // once
    quit_pending = true;
  } else if(!down && home_held) {
    home_held = false;
    if(home_down_time) { // a short press
      if(menu_open)
        resume_pending = true;
      else
        open_menu();
    }
  }
  return true;
}

static void menu_update() {
  uint32_t buttons = api_data.buttons;
  uint32_t pressed = buttons & ~last_buttons;
  last_buttons = buttons;

  if(resume_pending) {
    // so the game doesn't see the button that closed the menu
    if(!buttons)
      close_menu();
    return;
  }

  if(pressed & Button::DPAD_UP)
    selected = (selected + ItemCount - 1) % ItemCount;
  if(pressed & Button::DPAD_DOWN)
    selected = (selected + 1) % ItemCount;

  int adjust = 0;
  if(pressed & Button::DPAD_LEFT)
    adjust = -1;
  else if(pressed & Button::DPAD_RIGHT)
    adjust = 1;

  if(adjust) {
    auto s = current_settings();
    if(selected == Volume)
      s.volume = std::clamp(s.volume + adjust * volume_step, 0, 100);
    else if(selected == Brightness)
      s.brightness = std::clamp(s.brightness + adjust, 0, 15);
    web_set_system_settings(s);
    blit::volume = 0; // still paused
  }

  if(pressed & Button::A) {
    if(selected == Resume)
      resume_pending = true;
    else if(selected == Quit)
      quit_pending = true;
  }

  if(pressed & Button::B)
    resume_pending = true;
}

static void menu_render() {
  static ScrollingText title_text;
  const int w = screen.bounds.w, h = screen.bounds.h;
  const bool small = h < 100; // lores

  // dim the paused game once, it doesn't redraw underneath
  if(dim_pending) {
    screen.pen = theme::dim;
    screen.rectangle(Rect(0, 0, w, h));
    dim_pending = false;
  }

  static const char *const labels[ItemCount] = {"Resume", "Volume", "Brightness", "Quit to home"};
  static const char *const short_labels[ItemCount] = {"Resume", "Vol", "Light", "Quit"};

  const int row_h = small ? 10 : 14;
  const int title_h = small ? 0 : 17;
  const int x = small ? 1 : 8;
  Rect panel(x, 0, w - x * 2 - (small ? 2 : 4), title_h + row_h * ItemCount + 3);
  panel.y = (h - panel.h - (small ? 0 : 4)) / 2;

  draw_panel(panel);

  if(!small) {
    const char *battery = "100%";
    int battery_w = text_width(battery);
    screen.pen = theme::muted;
    screen.text(battery, minimal_font, Point(panel.x + panel.w - 10 - battery_w, panel.y + 5));

    draw_scrolling_text(title_text, metadata_title, Rect(panel.x + 6, panel.y + 5, panel.w - 20 - battery_w, 9));

    screen.pen = theme::line;
    screen.h_span(Point(panel.x + 1, panel.y + 16), panel.w - 2);
  }

  auto &s = current_settings();

  for(int i = 0; i < ItemCount; i++) {
    ListRow row(small ? short_labels[i] : labels[i]);
    if(i == Volume)
      row.bar = s.volume;
    else if(i == Brightness) {
      row.bar = s.brightness;
      row.bar_max = 15;
    }

    draw_row(Rect(panel.x + 1, panel.y + title_h + 2 + i * row_h, panel.w - 2, row_h), row, i == selected);
  }
}

bool web_system_menu_loop(uint32_t time) {
  current_settings(); // the page's volume from the first frame

  if(!menu_open)
    return false;

  menu_update();
  if(menu_open)
    menu_render();
  return true;
}
