#pragma once
#include <map>

#include "SDL.h"

#include "TouchLayout.hpp"

class System;

// On-screen D-pad and buttons for touch screens. On by default on Android,
// and on the desktop with --touch (the mouse acts as a finger).
class TouchControls {
	public:
		explicit TouchControls(System *target) : target(target) {}

		// Place the controls for this window size and game size.
		void resize(int win_w, int win_h, int game_w, int game_h);

		// Finger events. Returns true if the event was a finger event.
		bool handle_event(const SDL_Event &event);

		void draw(SDL_Renderer *renderer) const;

		const touch::Rect &screen() const { return layout.screen; }

	private:
		void update_buttons();

		System *target;
		touch::Layout layout{};
		int win_w = 1, win_h = 1;

		std::map<SDL_FingerID, uint32_t> fingers; // what each finger holds
		uint32_t pressed = 0;
};
