#pragma once

// The console in a web page (emscripten builds only).
// The page runs the OS and each game as its own module and passes launches,
// quits and settings between them. See docs/guides/web-console.md.

#include <cstdint>

#include "engine/api_private.hpp"

// launcher API: asks the page to start a game
bool web_launch(const char *path);
blit::CanLaunchResult web_can_launch(const char *path);

// blit::quit_to_home() and holding HOME: back to the OS
void web_exit(bool is_error);

int web_get_battery_level();
bool web_get_system_settings(blit::SystemSettings &settings);
bool web_set_system_settings(const blit::SystemSettings &settings);
bool web_get_system_info(blit::SystemInfo &info);

// once per frame with the HOME button: a short press opens the system menu, holding it quits.
// Returns false once the game has quit.
bool web_update_home(bool down, uint32_t time);

// runs the system menu instead of the game while it is open. Returns false when it is closed.
bool web_system_menu_loop(uint32_t time);
