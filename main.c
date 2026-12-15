#define ANSI_TERMINAL_GRAPHICS_IMPLEMENTATION
#include "ansi-terminal-graphics.h"

int main(void) {
    char string[] = "LOLOLOL";
    printfc((Color){255,0,0}, "test%s\n", string);
    Color green = {1,25,42};
    ColorHSV greenHSV = rgb_to_hsv(green);
    Color newgreen = hsv_to_rgb(greenHSV);
    printf("%d, %d, %d\n", newgreen.r, newgreen.g, newgreen.b);
    block((Color){255,0,0});
    pixel_u((Color){255,0,0});
    pixel_d((Color){255,0,0});
    printf("\n");
	return 0;
}
