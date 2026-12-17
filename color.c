#include "color.h"
#include "oklch.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int get_color(struct color *s, const char *t) {
	int len = strlen(t);
	for (int i = 0; i <= len; i++) {
		switch (t[i]) {
		case '#':
			if (get_hex(s, t, &i))
				return ++i;
			break;
		case 'r':
			if (get_rgb(s, t, &i))
				return ++i;
			break;
		case 'h':
			if (get_hsl(s, t, &i))
				return ++i;
			break;
		default:
			continue;
		}
	}
	return 0;
}

int get_rgb(struct color *s, const char *t, int *i) {
    int r,g,b,n;
    float a;
    if (sscanf(t+(*i), "rgb(%d, %d, %d)%n", &r, &g, &b, &n) == 3 && n != 0) {
        snprintf(s->str, COLOR_MAX_LEN * sizeof(char), "rgb(%d, %d, %d)", r, g, b);
        s->type = RGB;
        rgb_string_to_oklch(s->str, &s->oklch);
        *i += n;
        return 1;
    } else if (sscanf(t+(*i), "rgba(%d, %d, %d, %f)%n", &r, &g, &b, &a, &n) == 4 && n != 0) {
        snprintf(s->str, COLOR_MAX_LEN * sizeof(char), "rgba(%d, %d, %d, %1.2f)", r, g, b, a);
        s->type = RGBA;
        rgb_string_to_oklch(s->str, &s->oklch);
        *i += n;
        return 1;
    }
    return 0;
}

int get_hsl(struct color *s, const char *t, int *i) {
    int hue,sat,lum,n;
    float a;
    if (sscanf(t+(*i), "hsl(%d, %d%%, %d%%)%n", &hue, &sat, &lum, &n) == 3 && n != 0) {
        snprintf(s->str, COLOR_MAX_LEN * sizeof(char), "hsl(%d, %d%%, %d%%)", hue, sat, lum);
        s->type = HSL;
        hsl_string_to_oklch(s->str, &s->oklch);
        *i += n;
        return 1;
    } else if (sscanf(t+(*i), "hsla(%d, %d%%, %d%%, %f)%n", &hue, &sat, &lum, &a, &n) == 4 && n != 0) {
        snprintf(s->str, COLOR_MAX_LEN * sizeof(char), "hsla(%d, %d%%, %d%%, %1.2f)", hue, sat, lum, a);
        s->type = HSLA;
        hsl_string_to_oklch(s->str, &s->oklch);
        *i += n;
        return 1;
    }
    return 0;
}

int get_hex(struct color *s, const char *t, int *i) {
	int c = 0;
	s->str[c] = t[*i];
	do {
		c++;
		(*i)++;
		if (isxdigit(t[*i]))
			s->str[c] = t[*i];
		else {
			memset(s, 0, strlen(s->str));
			return 0;
		}
	} while (c < COLOR_MIN_LEN - 1);
	int j = *i;
	if (isxdigit(t[++j]) && isxdigit(t[++j])) {
		s->str[++c] = t[j - 1];
		s->str[++c] = t[j];
		*i += 2;
	}
	s->str[++c] = '\0';
    s->type = HEX;
    hex_to_oklch(s->str, &s->oklch);
	return 1;
}
