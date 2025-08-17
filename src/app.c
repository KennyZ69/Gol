/* app.c */

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <time.h>

#include "in/app.h"
#include "in/grid.h"

static SDL_Window *window;
static SDL_Renderer *renderer;

bool init() {
	srand(time(NULL));

	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("Game of Life", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	init_grid();

	return true;
}

void run() {
	bool running = true;
	SDL_Event ev;
	while (running) {
		while (SDL_PollEvent(&ev)) {
			if (ev.type == SDL_QUIT) {
				running = false;
			}
			if (ev.type == SDL_KEYDOWN) {
				switch (ev.key.keysym.sym) {
				case SDLK_ESCAPE:
				case SDLK_q:
					running = false;
					break;
				case SDLK_r:
					// TODO: reset somehow
					break;
				default:
					break;
				}
			}
		}

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black background
		SDL_RenderClear(renderer);

		// draw cells and grid here
		// update the game
		render_grid(renderer);
		
		SDL_RenderPresent(renderer);

		update_grid();

		SDL_Delay(100);
	}
}

void cleanup() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
