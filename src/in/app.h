/* app.h */

#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include "util.h"


bool init();

void run();

void cleanup();

void update_title(int generations, int pop);
