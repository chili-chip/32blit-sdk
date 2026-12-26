class System;
class TouchControls;

class Renderer {
	public:
		Renderer(SDL_Window *window, int width, int height);
		~Renderer();

		enum Mode {Stretch, KeepAspect, KeepPixels};

		void resize(int width, int height);
		void update(System *sys);
		void present();
		void set_mode(Mode mode);
		void read_pixels(int width, int height, Uint32 format, Uint8 *buffer);

		// Draw the game where the touch controls leave room, then the controls.
		void set_touch_controls(TouchControls *controls);

	private:
		void _render(SDL_Texture *target, SDL_Rect *destination);
		void create_textures();
		void fit_window(int old_width, int old_height);

		SDL_Window *window;

		int sys_width, sys_height; // the game's screen
		int win_width, win_height;

		Mode mode = KeepPixels;
		SDL_Renderer *renderer = nullptr;

		SDL_Texture *fb_texture = nullptr;
		SDL_Texture *fb_565_texture = nullptr;
		SDL_Texture *current = nullptr;

		TouchControls *touch = nullptr;
};
