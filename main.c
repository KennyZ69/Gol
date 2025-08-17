/* main.c */

#include "src/in/app.h"

int main(void) {
	if (!init()) {
		fprintf(stderr, "Error loading the app\n");
		return 1;
	}

	run();

	cleanup();
	return 0;
} 
