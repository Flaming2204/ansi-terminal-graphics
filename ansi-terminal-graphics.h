#ifndef ANSI_TERMINAL_GRAPHICS_H
#define ANSI_TERMINAL_GRAPHICS_H

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int r, g, b;
} Color;

typedef struct {
    float h, s, v;
} ColorHSV;

// Color conversion
ColorHSV rgb_to_hsv(Color c);
Color hsv_to_rgb(ColorHSV c);

// Printing
void hello_world();

void printfc(Color c, char *fmt, ...);

void block(Color c);
void pixel_u(Color c);
void pixel_d(Color c);

#endif //ANSI_TERMINAL_GRAPHICS_H




#ifdef ANSI_TERMINAL_GRAPHICS_IMPLEMENTATION

// Color conversion
ColorHSV rgb_to_hsv(Color c) {
    if (c.r < 0 || 255 < c.r || c.g < 0 || 255 < c.g || c.b < 0 || 255 < c.b) {
        fprintf(stderr, "ERROR: Invalid RGB color encountered: {%d,%d,%d}\n", c.r, c.g, c.b);
        exit(-1);
    }
    float r = (float)c.r / 255.0;
    float g = (float)c.g / 255.0;
    float b = (float)c.b / 255.0;
    float max = fmaxf(r, fmaxf(g, b));
    float min = fminf(r, fminf(g, b));
    float diff = max - min;
    
    float h = 0.0;
    if (diff < 10e-4) {
        h = 0.0;
    } else if (max == r) {
        h = 60.0 * (0.0 + (g-b)/diff);
    } else if (max == g) {
        h = 60.0 * (2.0 + (b-r)/diff);
    } else if (max == b) {
        h = 60.0 * (4.0 + (r-g)/diff);
    }
    if (h < 0.0) h += 360.0;

    float s = 0;
    if (max != 0) s = diff/max;
    float v = max;

    return (ColorHSV){h, s, v};
}

Color hsv_to_rgb(ColorHSV c) {
    if (c.h < 0 || 360 < c.h || c.s < 0 || 1 < c.s || c.v < 0 || 1 < c.v) {
        fprintf(stderr, "ERROR: Invalid HSV color encountered: {%f, %f, %f}\n", c.h, c.s, c.v);
        exit(-1);
    }
    float h = c.h;
    float s = c.s;
    float v = c.v;

    float hi = floorf(h/60.0);
    float f  = h/60.0 - hi;
    float p  = v * (1-s);
    float q  = v * (1-s*f);
    float t  = v * (1-s*(1-f));

    float r = v;
    float g = t;
    float b = p;
    if (fabsf(hi - 1) < 10e-4) {
        r = q;
        g = v;
        b = p;
    } else if (fabsf(hi - 2) < 10e-4) {
        r = p;
        g = v;
        b = t;
    } else if (fabsf(hi - 3) < 10e-4) {
        r = p;
        g = q;
        b = v;
    } else if (fabsf(hi - 4) < 10e-4) {
        r = t;
        g = p;
        b = v;
    } else if (fabsf(hi - 5) < 10e-4) {
        r = v;
        g = p;
        b = q;
    }

    int R = (int)roundf(r * 255);
    int G = (int)roundf(g * 255);
    int B = (int)roundf(b * 255);
    return (Color){R,G,B};
}

// Printing
void hello_world() {
    printf("Hello, World!\n");
}

void printfc(Color c, char *fmt, ...) {
    printf("\033[38;2;%d;%d;%dm", c.r, c.g, c.b);
    va_list argp;
    va_start(argp, fmt);
    vprintf(fmt, argp);
    va_end(argp);
    fflush(stdout);
    printf("\033[0m");
}

void block(Color c) {
    printf("\033[38;2;%d;%d;%dm█", c.r, c.g, c.b);
}
void pixel_u(Color c) {
    printf("\033[38;2;%d;%d;%dm▀", c.r, c.g, c.b);
}
void pixel_d(Color c) {
    printf("\033[38;2;%d;%d;%dm▄", c.r, c.g, c.b);
}

#endif //ANSI_TERMINAL_GRAPHICS_IMPLEMENTATION
