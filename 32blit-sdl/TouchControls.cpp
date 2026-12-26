#include <cmath>
#include <cstring>
#include <algorithm>

#include "TouchControls.hpp"
#include "System.hpp"
#include "engine/input.hpp"
#include "graphics/font.hpp"

void TouchControls::resize(int w, int h, int game_w, int game_h) {
	win_w = w;
	win_h = h;
	layout = touch::make_layout(w, h, game_w, game_h);
}

bool TouchControls::handle_event(const SDL_Event &event) {
	switch(event.type) {
		case SDL_FINGERDOWN:
		case SDL_FINGERMOTION:
			// finger positions are 0-1 across the window
			fingers[event.tfinger.fingerId] = touch::buttons_at(layout, int(event.tfinger.x * win_w), int(event.tfinger.y * win_h));
			break;

		case SDL_FINGERUP:
			fingers.erase(event.tfinger.fingerId);
			break;

		default:
			return false;
	}

	update_buttons();
	return true;
}

void TouchControls::update_buttons() {
	uint32_t now = 0;
	for(auto &f : fingers)
		now |= f.second;

	// only touch the buttons that changed, so a gamepad can still hold the rest
	uint32_t changed = now ^ pressed;
	for(uint32_t bit = 1; bit <= blit::Button::JOYSTICK; bit <<= 1) {
		if(changed & bit)
			target->set_button(bit, now & bit);
	}

	pressed = now;
}

// Look: soft white shapes over black, brighter while held.
static const SDL_Color idle_colour{255, 255, 255, 40};
static const SDL_Color held_colour{255, 255, 255, 120};
static const SDL_Color label_colour{255, 255, 255, 170};

// One rectangle per row: works on every SDL2 version.
static void fill_circle(SDL_Renderer *renderer, int cx, int cy, int r, SDL_Color c) {
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
	for(int dy = -r; dy < r; dy++) {
		float y = dy + 0.5f;
		int half = int(std::sqrt(float(r * r) - y * y) + 0.5f);
		SDL_Rect row{cx - half, cy + dy, half * 2, 1};
		SDL_RenderFillRect(renderer, &row);
	}
}

static void fill_rect(SDL_Renderer *renderer, int x, int y, int w, int h, SDL_Color c) {
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
	SDL_Rect r{x, y, w, h};
	SDL_RenderFillRect(renderer, &r);
}

// Text in the 32blit minimal font, scaled up, centred on (cx, cy).
static void draw_label(SDL_Renderer *renderer, const char *text, int cx, int cy, int px) {
	const auto &font = blit::minimal_font;
	const int height_bytes = (font.char_h + 7) / 8;
	const int char_size = font.char_w * height_bytes;

	int width = 0;
	for(const char *p = text; *p; p++)
		width += font.char_w_variable[*p - ' '] + 1;

	int x = cx - width * px / 2;
	int y = cy - font.char_h * px / 2;

	SDL_SetRenderDrawColor(renderer, label_colour.r, label_colour.g, label_colour.b, label_colour.a);
	for(const char *p = text; *p; p++) {
		int idx = *p - ' ';
		const uint8_t *chr = &font.data[idx * char_size];
		for(int col = 0; col < font.char_w_variable[idx]; col++) {
			for(int row = 0; row < font.char_h; row++) {
				if(chr[col * height_bytes + row / 8] & (1 << (row & 7))) {
					SDL_Rect r{x + col * px, y + row * px, px, px};
					SDL_RenderFillRect(renderer, &r);
				}
			}
		}
		x += (font.char_w_variable[idx] + 1) * px;
	}
}

void TouchControls::draw(SDL_Renderer *renderer) const {
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	// D-pad: a cross, each arm lights up while held
	const auto &d = layout.dpad;
	int arm = d.r * 2 / 3; // arm width
	fill_rect(renderer, d.x - d.r, d.y - arm / 2, d.r * 2, arm, idle_colour);
	fill_rect(renderer, d.x - arm / 2, d.y - d.r, arm, d.r - arm / 2, idle_colour);
	fill_rect(renderer, d.x - arm / 2, d.y + arm / 2, arm, d.r - arm / 2, idle_colour);

	int len = d.r - arm / 2;
	if(pressed & blit::Button::DPAD_LEFT)  fill_rect(renderer, d.x - d.r, d.y - arm / 2, len, arm, held_colour);
	if(pressed & blit::Button::DPAD_RIGHT) fill_rect(renderer, d.x + arm / 2, d.y - arm / 2, len, arm, held_colour);
	if(pressed & blit::Button::DPAD_UP)    fill_rect(renderer, d.x - arm / 2, d.y - d.r, arm, len, held_colour);
	if(pressed & blit::Button::DPAD_DOWN)  fill_rect(renderer, d.x - arm / 2, d.y + arm / 2, arm, len, held_colour);

	// round buttons; Start and Select are small with the name underneath
	for(auto &k : layout.keys) {
		fill_circle(renderer, k.x, k.y, k.r, (pressed & k.button) ? held_colour : idle_colour);

		if(std::strlen(k.label) == 1)
			draw_label(renderer, k.label, k.x, k.y, std::max(1, k.r / 6));
		else
			draw_label(renderer, k.label, k.x, k.y + k.r * 2, std::max(1, k.r / 7));
	}
}
