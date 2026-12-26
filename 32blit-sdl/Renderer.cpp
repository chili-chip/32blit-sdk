#include <algorithm>
#include <cstdio>
#include <cmath>
#include <iostream>
#include "SDL.h"

#include "graphics/surface.hpp"

#include "Renderer.hpp"
#include "System.hpp"
#include "TouchControls.hpp"

Renderer::Renderer(SDL_Window *window, int width, int height) : window(window), sys_width(width), sys_height(height) {
	//SDL_SetHint(SDL_HINT_RENDER_DRIVER, "openGL");
	renderer = SDL_CreateRenderer(window, -1, 0);
	if (renderer == nullptr) {
		std::cerr << "could not create renderer: " << SDL_GetError() << std::endl;
	}

	int w, h;
	SDL_GetWindowSize(window, &w, &h);
	resize(w, h);
  set_mode(mode);

	// Clear the window.
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	SDL_RenderPresent(renderer);

  create_textures();
}

void Renderer::create_textures() {
  SDL_DestroyTexture(fb_texture);
  SDL_DestroyTexture(fb_565_texture);
  fb_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, sys_width, sys_height);
  fb_565_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_BGR565, SDL_TEXTUREACCESS_STREAMING, sys_width, sys_height);
  current = fb_texture;
}

Renderer::~Renderer() {
	SDL_DestroyTexture(fb_texture);
	SDL_DestroyTexture(fb_565_texture);
	SDL_DestroyRenderer(renderer);
}

void Renderer::set_mode(Mode new_mode) {
	mode = new_mode;

  if(touch) {
    // the touch layout places the game itself, in window pixels
    SDL_RenderSetLogicalSize(renderer, 0, 0);
    SDL_RenderSetIntegerScale(renderer, SDL_FALSE);
    SDL_RenderSetScale(renderer, 1.0f, 1.0f);
    return;
  }

  SDL_RenderSetLogicalSize(renderer, sys_width, sys_height);

  // scaling by whole numbers can't shrink, so a game bigger than its window (a phone's browser) would be cut off
  int out_w = 0, out_h = 0;
  SDL_GetRendererOutputSize(renderer, &out_w, &out_h);
  bool fits = out_w >= sys_width && out_h >= sys_height;
  SDL_RenderSetIntegerScale(renderer, (mode == KeepPixels && fits) ? SDL_TRUE : SDL_FALSE);

  if (mode == Stretch) {
    // override the automatic scaling to not preserve the ratio
    SDL_RenderSetViewport(renderer, nullptr);

    SDL_RenderSetScale(renderer, (float)win_width / sys_width, (float)win_height / sys_height);
	}
}

void Renderer::resize(int width, int height) {
	win_width = width;
	win_height = height;

  set_mode(mode);
}

// Give a new screen size a window of its shape, at a whole-number scale.
void Renderer::fit_window(int old_width, int old_height) {
#if !defined(__ANDROID__) && !defined(__EMSCRIPTEN__) // the phone or the page sets the size there
  if(SDL_GetWindowFlags(window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_MAXIMIZED))
    return;

  // a window of the right shape can stay, unless it would be tiny
  if(sys_width * old_height == sys_height * old_width && win_width >= sys_width * 2 && win_height >= sys_height * 2)
    return;

  int scale = std::max(2, 256 / std::max(sys_width, sys_height));

  int display = std::max(0, SDL_GetWindowDisplayIndex(window));
  SDL_Rect usable;
  if(SDL_GetDisplayUsableBounds(display, &usable) != 0)
    return;

  while(scale > 1 && (sys_width * scale > usable.w || sys_height * scale > usable.h))
    scale--;

  SDL_SetWindowMinimumSize(window, sys_width, sys_height);
  SDL_SetWindowSize(window, sys_width * scale, sys_height * scale);
  SDL_GetWindowSize(window, &win_width, &win_height);

  // it grows to the right and down, bring it back if that is off the screen
  int x, y;
  SDL_GetWindowPosition(window, &x, &y);
  if(x + win_width > usable.x + usable.w || y + win_height > usable.y + usable.h)
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED_DISPLAY(display), SDL_WINDOWPOS_CENTERED_DISPLAY(display));
#endif
}

void Renderer::update(System *sys) {
  auto size = sys->frame_size();

  if(size.w != sys_width || size.h != sys_height) {
    int old_width = sys_width, old_height = sys_height;
    sys_width = size.w;
    sys_height = size.h;
    create_textures();
    fit_window(old_width, old_height);
    set_mode(mode);
  }

  auto format = blit::PixelFormat(sys->format());

	current = format == blit::PixelFormat::RGB565 ? fb_565_texture : fb_texture;

	sys->update_texture(current);
}

void Renderer::_render(SDL_Texture *target, SDL_Rect *destination) {
	SDL_SetRenderTarget(renderer, target);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	SDL_RenderCopy(renderer, current, nullptr, destination);
}

void Renderer::set_touch_controls(TouchControls *controls) {
  touch = controls;
  set_mode(mode);
}

void Renderer::present() {
  if(touch) {
    int out_w, out_h;
    SDL_GetRendererOutputSize(renderer, &out_w, &out_h);

    touch->resize(out_w, out_h, sys_width, sys_height);

    auto &s = touch->screen();
    SDL_Rect dest{s.x, s.y, s.w, s.h};
    _render(nullptr, &dest);
    touch->draw(renderer);
    SDL_RenderPresent(renderer);
    return;
  }

  SDL_Rect dest;
  dest.x = 0;
  dest.y = 0;
  dest.w = sys_width;
  dest.h = sys_height;

	_render(nullptr, &dest);
	SDL_RenderPresent(renderer);
}

void Renderer::read_pixels(int width, int height, Uint32 format, Uint8 *buffer) {
	SDL_Texture *record_target = SDL_CreateTexture(renderer, format, SDL_TEXTUREACCESS_TARGET, width, height);
	_render(record_target, nullptr);
	SDL_RenderReadPixels(renderer, nullptr, format, buffer, width*SDL_BYTESPERPIXEL(format));
	SDL_DestroyTexture(record_target);
}

