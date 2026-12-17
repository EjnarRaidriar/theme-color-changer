#include "oklch.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MINIMUM_CHROMA 0.20

/* -------------------------------------------------------
 * Helpers
 * ----------------------------------------------------- */

double clamp(double x, double min, double max) {
	return fmax(min, fmin(max, x));
}

double deg_to_rad(double h) { return h * PI / 180.0; }

double rad_to_deg(double h) { return h * 180.0 / PI; }

double srgb_to_linear(double x) {
	return x <= 0.04045 ? x / 12.92 : pow((x + 0.055) / 1.055, 2.4);
}

double linear_to_srgb(double x) {
	return x <= 0.0031308 ? 12.92 * x : 1.055 * pow(x, 1.0 / 2.4) - 0.055;
}

/* -------------------------------------------------------
 * RGB <-> OKLCH
 * ----------------------------------------------------- */

struct oklch rgb_to_oklch(struct rgb rgb) {
	double r = srgb_to_linear(rgb.r / 255.0);
	double g = srgb_to_linear(rgb.g / 255.0);
	double b = srgb_to_linear(rgb.b / 255.0);

	// Linear RGB -> LMS
	double l = 0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b;
	double m = 0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b;
	double s = 0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b;

	l = cbrt(l);
	m = cbrt(m);
	s = cbrt(s);

	// LMS -> OKLab
	double L = 0.2104542553 * l + 0.7936177850 * m - 0.0040720468 * s;
	double A = 1.9779984951 * l - 2.4285922050 * m + 0.4505937099 * s;
	double B = 0.0259040371 * l + 0.7827717662 * m - 0.8086757660 * s;

	struct oklch out;

	out.l = L;
	out.c = sqrt(A * A + B * B);
	out.h = rad_to_deg(atan2(B, A));

	if (out.h < 0)
		out.h += 360.0;

	// Hue is undefined for neutral colors.
	if (out.c < 0.000001)
		out.h = 0.0;

	out.a = rgb.a;

	return out;
}

struct rgb oklch_to_rgb(struct oklch color) {
	double h = deg_to_rad(color.h);

	double A = color.c * cos(h);
	double B = color.c * sin(h);

	// OKLab -> LMS
	double l = color.l + 0.3963377774 * A + 0.2158037573 * B;
	double m = color.l - 0.1055613458 * A - 0.0638541728 * B;
	double s = color.l - 0.0894841775 * A - 1.2914855480 * B;

	l = l * l * l;
	m = m * m * m;
	s = s * s * s;

	// LMS -> Linear RGB
	double r = 4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s;
	double g = -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s;
	double b = -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s;

	// Linear RGB -> sRGB
	r = linear_to_srgb(r);
	g = linear_to_srgb(g);
	b = linear_to_srgb(b);

	struct rgb out;

	// Clip to sRGB gamut.
	out.r = (uint8_t)round(clamp(r, 0.0, 1.0) * 255.0);
	out.g = (uint8_t)round(clamp(g, 0.0, 1.0) * 255.0);
	out.b = (uint8_t)round(clamp(b, 0.0, 1.0) * 255.0);
	out.a = clamp(color.a, 0.0, 1.0);

	return out;
}

/* -------------------------------------------------------
 * HEX -> RGB
 * Supports #RGB, #RGBA, #RRGGBB, #RRGGBBAA
 * ----------------------------------------------------- */

int hex_to_rgb(const char *hex, struct rgb *out) {
	if (!hex || !out)
		return 0;

	if (*hex == '#')
		hex++;

	size_t len = strlen(hex);

	int r, g, b, a = 255;

	// Validate hexadecimal characters.
	for (size_t i = 0; i < len; i++) {
		if (!isxdigit((unsigned char)hex[i]))
			return 0;
	}

	if (len == 3 || len == 4) {
		r = (int)strtol((char[]){hex[0], 0}, NULL, 16) * 17;
		g = (int)strtol((char[]){hex[1], 0}, NULL, 16) * 17;
		b = (int)strtol((char[]){hex[2], 0}, NULL, 16) * 17;

		if (len == 4)
			a = (int)strtol((char[]){hex[3], 0}, NULL, 16) * 17;
	} else if (len == 6 || len == 8) {
		char tmp[3] = {0};

		tmp[0] = hex[0];
		tmp[1] = hex[1];
		r = (int)strtol(tmp, NULL, 16);

		tmp[0] = hex[2];
		tmp[1] = hex[3];
		g = (int)strtol(tmp, NULL, 16);

		tmp[0] = hex[4];
		tmp[1] = hex[5];
		b = (int)strtol(tmp, NULL, 16);

		if (len == 8) {
			tmp[0] = hex[6];
			tmp[1] = hex[7];
			a = (int)strtol(tmp, NULL, 16);
		}
	} else {
		return 0;
	}

	out->r = r;
	out->g = g;
	out->b = b;
	out->a = a / 255.0;

	return 1;
}

/* -------------------------------------------------------
 * HSL <-> RGB
 * H, S and L use degrees and percentages.
 * ----------------------------------------------------- */

struct rgb hsl_to_rgb(struct hsl hsl) {
	double h = fmod(hsl.h, 360.0);
	if (h < 0)
		h += 360.0;

	double s = clamp(hsl.s / 100.0, 0.0, 1.0);
	double l = clamp(hsl.l / 100.0, 0.0, 1.0);

	double c = (1.0 - fabs(2.0 * l - 1.0)) * s;
	double x = c * (1.0 - fabs(fmod(h / 60.0, 2.0) - 1.0));
	double m = l - c / 2.0;

	double r = 0, g = 0, b = 0;

	if (h < 60) {
		r = c;
		g = x;
	} else if (h < 120) {
		r = x;
		g = c;
	} else if (h < 180) {
		g = c;
		b = x;
	} else if (h < 240) {
		g = x;
		b = c;
	} else if (h < 300) {
		r = x;
		b = c;
	} else {
		r = c;
		b = x;
	}

	struct rgb out = {.r = (uint8_t)round((r + m) * 255),
					  .g = (uint8_t)round((g + m) * 255),
					  .b = (uint8_t)round((b + m) * 255),
					  .a = clamp(hsl.a, 0.0, 1.0)};

	return out;
}

struct hsl rgb_to_hsl(struct rgb rgb) {
	double r = rgb.r / 255.0;
	double g = rgb.g / 255.0;
	double b = rgb.b / 255.0;

	double max = fmax(r, fmax(g, b));
	double min = fmin(r, fmin(g, b));
	double d = max - min;

	struct hsl out = {0};

	out.l = (max + min) / 2.0;
	out.a = rgb.a;

	if (d == 0) {
		out.h = 0;
		out.s = 0;
		return out;
	}

	out.s = d / (1.0 - fabs(2.0 * out.l - 1.0));

	if (max == r)
		out.h = 60.0 * fmod((g - b) / d, 6.0);
	else if (max == g)
		out.h = 60.0 * ((b - r) / d + 2.0);
	else
		out.h = 60.0 * ((r - g) / d + 4.0);

	if (out.h < 0)
		out.h += 360.0;

	out.s *= 100.0;
	out.l *= 100.0;

	return out;
}

/* -------------------------------------------------------
 * RGB / HSL / HEX -> OKLCH
 * ----------------------------------------------------- */

int hex_to_oklch(const char *hex, struct oklch *out) {
	if (!out)
		return 0;
	struct rgb rgb;

	if (!hex_to_rgb(hex, &rgb))
		return 0;

	*out = rgb_to_oklch(rgb);
	return 1;
}

int rgb_to_oklch_from_rgb(struct rgb rgb, struct oklch *out) {
	if (!out)
		return 0;

	*out = rgb_to_oklch(rgb);
	return 1;
}

int hsl_to_oklch_from_hsl(struct hsl hsl, struct oklch *out) {
	if (!out)
		return 0;

	*out = rgb_to_oklch(hsl_to_rgb(hsl));
	return 1;
}

/* -------------------------------------------------------
 * String parsers
 * ----------------------------------------------------- */

int rgb_string_to_oklch(const char *str, struct oklch *out) {
	if (!str || !out)
		return 0;

	double r, g, b, a = 1.0;

	int n = sscanf(str, " rgb ( %lf , %lf , %lf , %lf )", &r, &g, &b, &a);

	if (n < 3)
		return 0;

	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255 || a < 0 ||
		a > 1)
		return 0;

	struct rgb rgb = {.r = (uint8_t)round(r),
					  .g = (uint8_t)round(g),
					  .b = (uint8_t)round(b),
					  .a = a};

	*out = rgb_to_oklch(rgb);
	return 1;
}

int hsl_string_to_oklch(const char *str, struct oklch *out) {
	if (!str || !out)
		return 0;

	double h, s, l, a = 1.0;

	int n = sscanf(str, " hsl ( %lf , %lf %% , %lf %% , %lf )", &h, &s, &l, &a);

	if (n < 3)
		return 0;

	if (s < 0 || s > 100 || l < 0 || l > 100 || a < 0 || a > 1)
		return 0;

	struct hsl hsl = {.h = h, .s = s, .l = l, .a = a};

	*out = rgb_to_oklch(hsl_to_rgb(hsl));
	return 1;
}

/* -------------------------------------------------------
 * OKLCH -> HEX
 * ----------------------------------------------------- */

int oklch_to_hex(struct oklch color, char *out, size_t size) {
	if (!out || size < 10)
		return 0;

	struct rgb rgb = oklch_to_rgb(color);

    if (rgb.a == 1.0) {
        snprintf(out, size, "#%02x%02x%02x", rgb.r, rgb.g, rgb.b);
    } else {
        snprintf(out, size, "#%02x%02x%02x%02x", rgb.r, rgb.g, rgb.b,
                (unsigned int)round(rgb.a * 255));
    }

	return 1;
}

/* -------------------------------------------------------
 * OKLCH -> RGB/RGBA
 * ----------------------------------------------------- */

int oklch_to_rgb_string(struct oklch color, char *out, size_t size) {
	if (!out || size < 32)
		return 0;

	struct rgb rgb = oklch_to_rgb(color);

	if (rgb.a < 1.0) {
		snprintf(out, size, "rgba(%u, %u, %u, %.3f)", rgb.r, rgb.g, rgb.b,
				 rgb.a);
	} else {
		snprintf(out, size, "rgb(%u, %u, %u)", rgb.r, rgb.g, rgb.b);
	}

	return 1;
}

/* -------------------------------------------------------
 * OKLCH -> HSL/HSLA
 * ----------------------------------------------------- */

int oklch_to_hsl_string(struct oklch color, char *out, size_t size) {
	if (!out || size < 48)
		return 0;

	struct rgb rgb = oklch_to_rgb(color);
	struct hsl hsl = rgb_to_hsl(rgb);

	if (hsl.a < 1.0) {
		snprintf(out, size, "hsla(%.1f, %.1f%%, %.1f%%, %.3f)", hsl.h, hsl.s,
				 hsl.l, hsl.a);
	} else {
		snprintf(out, size, "hsl(%.1f, %.1f%%, %.1f%%)", hsl.h, hsl.s, hsl.l);
	}

	return 1;
}

static double hue_diff(double from, double to) {
	return fmod(to - from + 540.0, 360.0) - 180.0;
}

struct oklch color_delta(struct oklch o, struct oklch r) {
	struct oklch d = {0};
    d.l = o.l > 0.0001
        ? r.l / o.l
        : 1.0;
    d.c = o.c > 0.0001
        ? r.c / o.c
        : 1.0;
	d.h = hue_diff(o.h, r.h);
	return d;
}

struct oklch transform_color(struct oklch c, struct oklch d) {
	c.l = clamp(c.l * d.l, 0.0, 1.0);
	c.c = fmax(0.0, c.c * d.c);
	if (c.c > 0.005)
        c.h = fmod(c.h + d.h + 360.0, 360.0);
	return c;
}

double hue_distance(double h1, double h2) {
    double diff = fmod(h1 - h2 + 540.0, 360.0) - 180.0;
    return fabs(diff);
}

int is_color_derived(struct oklch color, struct oklch base, double hue_tolerance) {
    if (base.c < 0.01)
        return 0;
    double min_chroma = fmax(0.012, base.c * MINIMUM_CHROMA);
    if (color.c < min_chroma)
        return 0;

    if (hue_distance(color.h, base.h) > hue_tolerance)
        return 0;
    return 1;
}
