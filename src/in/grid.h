/* grid.h */

#pragma once

#include <SDL2/SDL_render.h>
#include "util.h"

#define GRID_HEIGHT SCREEN_HEIGHT/2
#define GRID_WIDTH SCREEN_WIDTH/2
#define CELL_SIZE 12

void init_grid();

int render_grid(SDL_Renderer *r, Camera *cam);

int get_neighbors(int x, int y);

void update_grid(int *pop);

void toggle_cell(int mx, int my);
