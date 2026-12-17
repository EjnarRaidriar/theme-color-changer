#include "color.h"
#include "oklch.h"
#include <stdlib.h>

int arg_colors(int cc, struct color *c, int *argc, char **argv);

int main(int argc, char **argv) {
    struct color *c = (struct color *)malloc(sizeof(struct color) * 3);
    // get_color(c, *++argv);
    // printf("%s\n", c->str);

    if (!arg_colors(3, c, &argc, argv))
        return 1;
    struct oklch delta = color_delta(c[0].oklch, c[1].oklch);
    printf("delta\nc:%.2f h:%.2f l:%.2f\n", delta.c, delta.h, delta.l);
    char s[50];
    if (is_color_derived(c[2].oklch, c[0].oklch, 45.0))
        printf("derived\n");
    oklch_to_hex(transform_color(c[2].oklch, delta), s, 50);
    printf("c:%.2f h:%.2f l:%.2f\n", c[2].oklch.c, c[2].oklch.h, c[2].oklch.l);
    printf("%s\n", s);

    return 0;
}

int arg_colors(int cc, struct color *c, int *argc, char **argv) {
	if (*argc == 1) {
		printf("No arguments\n");
		return 1;
	}

    int i = 0;
    while (*--argc && cc--) {
        if (get_color(&(c[i]), *++argv) == 0) {
            fprintf(stderr, "%d argument not a color :%s\n", i+1, *argv);
            return 0;
        }
        printf("c:%.2f h:%.2f l:%.2f\n", c[i].oklch.c, c[i].oklch.h, c[i].oklch.l);
        i++;
    }
    return 1;
}
