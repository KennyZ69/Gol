/* app.c */

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <time.h>

#include "in/app.h"
#include "in/grid.h"

static SDL_Window *window;
static SDL_Renderer *renderer;

Camera cam;
// Camera *cam;

bool init() {
	srand(time(NULL));

	SDL_Init(SDL_INIT_VIDEO);
	window = SDL_CreateWindow("Game of Life", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	init_grid();
	cam = (Camera){1.0f, 0.0f, 0.0f};

	return true;
}

void reset() {
	init_grid();
	cam = (Camera){1.0f, 0.0f, 0.0f};
}

void run() {
	bool running = true;
	bool paused = false;
	int pop = 0, generations = 0;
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
					reset();
					break;
				case SDLK_SPACE:
					paused = !paused;
					break;
				case SDLK_LEFT:
					cam.offX -= 20 / cam.zoom;
					break;
				case SDLK_RIGHT:
					cam.offX += 20 / cam.zoom;
					break;
				case SDLK_UP:
					cam.offY -= 20 / cam.zoom;
					break;
				case SDLK_DOWN:
					cam.offY += 20 / cam.zoom;
					break;
				default:
					break;
				}
			}
			if (ev.type == SDL_MOUSEBUTTONDOWN) {
				int mx = (ev.button.x / cam.zoom) + cam.offX;
				int my = (ev.button.y / cam.zoom) + cam.offY;
				mx /= CELL_SIZE;
				my /= CELL_SIZE;
				toggle_cell(mx, my);
			}
			if (ev.type == SDL_MOUSEWHEEL) {
				if (ev.wheel.y < 0) {
					cam.zoom *= 0.9f;
				} else if (ev.wheel.y > 0) cam.zoom *= 1.1f;
				if (cam.zoom < 0.1f) cam.zoom = 0.1f;
			}
		}

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black background
		SDL_RenderClear(renderer);

		// draw cells and grid here
		// update the game
		pop = render_grid(renderer, &cam);
		
		SDL_RenderPresent(renderer);

		if (!paused) {
			update_grid(&pop);
			generations++;
			update_title(generations, pop);
		}
		SDL_Delay(100);
	}
}

void cleanup() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void update_title(int generations, int pop) {
	char title[128];
	snprintf(title, sizeof(title), "Game of Life - Gen: %d | Pop: %d", generations, pop);
	SDL_SetWindowTitle(window, title);
}
