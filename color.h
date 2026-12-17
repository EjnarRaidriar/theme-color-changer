#ifndef COLOR_H
#define COLOR_H

#include "oklch.h"

#define COLOR_MIN_LEN 7
#define COLOR_MAX_LEN 26
#define COLOR_BUF_SIZE 46

enum color_type {
    HEX, RGB, RGBA, HSL, HSLA
};

struct color {
    enum color_type type;
    char str[COLOR_BUF_SIZE];
    struct oklch oklch;
};

/*
 * buf - buffer where one color will be stored,
 * line - null terminated string
 * return - 0 for no color found, non-zero for index of line after last color char,
 */
int get_color(struct color *buf, const char *line);
/*
 * s - buffer for color
 * t - read string to check
 * i - start reading t at index i
 * return 0 if fail, 1 if success
 */
int get_rgb(struct color *s, const char *t, int *i);
/*
 * s - buffer for color
 * t - read string to check
 * i - start reading t at index i
 * return 0 if fail, 1 if success
 */
int get_hsl(struct color *s, const char *t, int *i);
/*
 * s - buffer for color
 * t - read string to check
 * i - start reading t at index i
 * return 0 if fail, 1 if success
 */
int get_hex(struct color *s, const char *t, int *i);

#endif
