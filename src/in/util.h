/* util.h */

#pragma once

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 1000

typedef short int i8;

#define bool i8
#define true 1
#define false 0

typedef struct {
	float zoom;
	float offX, offY;
} Camera;
