/* grid.c */

#include "in/grid.h"
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>

int grid[GRID_HEIGHT][GRID_WIDTH];
int state_grid[GRID_HEIGHT][GRID_WIDTH]; // used for updating

int glider[3][3] = {
    {0,1,0},
    {0,0,1},
    {1,1,1}
};

void init_grid() {
	for (int y = 0; y < GRID_HEIGHT; y++) {
		for (int x = 0; x < GRID_WIDTH; x++) {
			grid[y][x] = 0; // 0 = dead; 1 = alive
			// grid[y][x] = rand() % 2;
		}
	}

	// int startx = 10, starty = 10;
	// for (int y = 0; y < 3; y++) {
	// 	for (int x = 0; x < 3; x++) {
	// 		grid[starty + y][startx + x] = glider[y][x];
	// 	}
	// }
	grid[10][11] = 1;
	grid[11][12] = 1;
	grid[12][10] = 1;
	grid[12][11] = 1;
	grid[12][12] = 1;
}

void render_grid(SDL_Renderer *r) {
	SDL_Rect cell;
	cell.w = CELL_SIZE;
	cell.h = CELL_SIZE;

	SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
	for (int y = 0; y < GRID_HEIGHT; y++) {
		for (int x = 0; x < GRID_WIDTH; x++) {
			if (grid[y][x]) {
				cell.x = x * cell.w;
				cell.y = y * cell.h;
				SDL_RenderFillRect(r, &cell);
			}
		}
	}
}

int get_neighbors(int x, int y) {
	int count = 0;
	for (int dy = -1; dy <= 1; dy++) {
		for (int dx = -1; dx <= 1; dx++) {
			if (dx == 0 && dy == 0) continue;
			int nx = x + dx;
			int ny = y + dy;
			if (nx >= 0 && nx < GRID_WIDTH && ny >= 0 && ny < GRID_HEIGHT) {
				if (grid[ny][nx]) count++;
			}
		}
	}

	return count;
}

void update_grid() {
	for (int y = 0; y < GRID_HEIGHT; y++) {
		for (int x = 0; x < GRID_WIDTH; x++) {
			int neighbors = get_neighbors(x, y);

			if (grid[y][x] == 1) {
				if (neighbors < 2 || neighbors > 3) {
					state_grid[y][x] = 0;
				} else {
					state_grid[y][x] = 1;
				}
			} else {
				if (neighbors == 3) {
					state_grid[y][x] = 1;
				} else {
					state_grid[y][x] = 0;
				}
			} 
		}
	}

	for (int y = 0; y < GRID_HEIGHT; y++) {
		for (int x = 0; x < GRID_WIDTH; x++) {
			grid[y][x] = state_grid[y][x];
		}
	}
}
