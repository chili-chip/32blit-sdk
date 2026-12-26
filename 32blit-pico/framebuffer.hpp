#pragma once
#include <cstdint>

#include "config.h"
#include "engine/api_private.hpp"

// The framebuffer a game starts with: the board's own screen size.
extern uint16_t default_framebuffer[FRAMEBUFFER_SIZE];

// Hands the loader the default framebuffer.
void init_framebuffer();

// blit::api.set_screen_mode_format, but a size that does not fit the default
// framebuffer gets one from the game's heap. Nothing changes if it fails.
bool set_screen_mode_framebuffer(blit::ScreenMode mode, blit::SurfaceTemplate &surf);
