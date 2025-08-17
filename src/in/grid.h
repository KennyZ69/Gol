/* grid.h */

#include <SDL2/SDL_render.h>
#include "util.h"

#define GRID_HEIGHT SCREEN_HEIGHT/2
#define GRID_WIDTH SCREEN_WIDTH/2
#define CELL_SIZE 4

void init_grid();

void render_grid(SDL_Renderer *r);

int get_neighbors(int x, int y);

void update_grid();
