#ifndef OKLCH_H
#define OKLCH_H

#include <stdint.h>
#include <stdio.h>

#define PI 3.14159265358979323846

struct rgb {
	uint8_t r, g, b;
	double a;
};

struct hsl {
	double h, s, l, a;
};

struct oklch {
	double l, c, h, a;
};

struct oklch rgb_to_oklch(struct rgb rgb);
struct rgb oklch_to_rgb(struct oklch color);

int hex_to_rgb(const char *hex, struct rgb *out);

struct rgb hsl_to_rgb(struct hsl hsl);
struct hsl rgb_to_hsl(struct rgb rgb);

int hex_to_oklch(const char *hex, struct oklch *out);
int rgb_to_oklch_from_rgb(struct rgb rgb, struct oklch *out);
int hsl_to_oklch_from_hsl(struct hsl hsl, struct oklch *out);

int rgb_string_to_oklch(const char *str, struct oklch *out);
int hsl_string_to_oklch(const char *str, struct oklch *out);

int oklch_to_hex(struct oklch color, char *out, size_t size);
int oklch_to_rgb_string(struct oklch color, char *out, size_t size);
int oklch_to_hsl_string(struct oklch color, char *out, size_t size);

// double hue_diff(double from, double to);
struct oklch color_delta(struct oklch original, struct oklch replacement);
struct oklch transform_color(struct oklch color, struct oklch delta);
struct oklch replace(struct oklch replace, struct oklch new_main, struct oklch old_main);

int is_color_derived(struct oklch color, struct oklch base, double hue_tolerance);

#endif
