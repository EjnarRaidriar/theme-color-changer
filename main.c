#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "color.h"
#include "oklch.h"

#define LOG_FILE "colors.log"

#define MAXLINES 1000
#define MAX_LINE_LEN 256

#define HUE_DIFF 30

// copy contents of t into s
void fcopy(FILE *s, FILE *t) {
	rewind(s);
	rewind(t);
	char buf[4096];
	size_t bytes_read;
	while ((bytes_read = fread(buf, 1, sizeof(buf), t)) > 0) {
		fwrite(buf, 1, bytes_read, s);
	}
}

FILE *transform_colors(FILE *file, struct oklch base, struct oklch delta) {
	char *line = NULL;
	size_t size = 0;
	ssize_t len;
	struct color c;

	FILE *fp;
	if ((fp = tmpfile()) == NULL) {
		fprintf(stderr, "Failed to create temporary file\n");
		fclose(file);
		exit(1);
	}

	while ((len = getline(&line, &size, file)) != -1) {
		char *p = line;
		while (*p != '\0') {
			int i = get_color(&c, p);
			if (i == 0) {
				fprintf(fp, "%s", p);
				break;
			}
			int original_c_len = strlen(c.str);
			if (is_color_derived(base, c.oklch, HUE_DIFF)) {
                printf("%s -> ", c.str);
				oklch_to_hex(transform_color(c.oklch, delta), c.str,
							 sizeof(c.str));
                printf("%s\n", c.str);
			}
			fprintf(fp, "%.*s", i - original_c_len, p);
			fprintf(fp, "%s", c.str);
			p += i;
		}
	}
	return fp;
}

int arg_colors(struct color *c, struct color *r, int *argc, char **argv);

int main(int argc, char *argv[]) {
	FILE *fp;
	char *line;
	size_t size = 0;

	if (argc == 1) {
		printf("Usage: colors <current_color> <new_color> <change_file> ...\n");
		return 1;
	}

	struct color current;
	struct color replacement;

	if (!arg_colors(&current, &replacement, &argc, argv)) {
		return 1;
	}

	time_t now = time(NULL);
	struct tm *local = localtime(&now);
	char time_str[64];
	strftime(time_str, sizeof(time_str), "%H:%M:%S %d-%m-%Y", local);

	FILE *log;
	if ((log = fopen(LOG_FILE, "a")) == NULL) {
		printf("Error, couldn't open log file\n");
		return 1;
	}
	fprintf(log, "%s -> %s %d %s\n", current.str, replacement.str, HUE_DIFF,
			time_str);

	struct oklch delta = color_delta(current.oklch, replacement.oklch);

	int i = 3;
	while (--argc > 0) {
		if ((fp = fopen(argv[i], "r")) == NULL) {
			printf("Error on: %s\n", *argv);
			perror("fopen");
			return 1;
		} else {
			printf("changing colors in file %s\n", *argv);
			FILE *tmp = transform_colors(fp, current.oklch, delta);
			fclose(fp);
			remove(argv[i]);
			if ((fp = fopen(argv[i], "wb")) == NULL) {
				printf("Error, couldn't create %s\n", argv[i]);
				return 1;
			}
			fcopy(fp, tmp);
			fprintf(log, "%s\n", argv[i]);
			fclose(fp);
			fclose(tmp);
			i++;
		}
	}

	return 0;
}

int arg_colors(struct color *c, struct color *r, int *argc, char **argv) {
	if (get_color(c, argv[1]) == 0) {
		fprintf(stderr, "first argument not a color: %s\n", argv[1]);
		printf("Usage: colors <current_color> <new_color> <change_file> ...\n");
		return 0;
	};
	if (get_color(r, argv[2]) == 0) {
		fprintf(stderr, "second argument not a color: %s\n", argv[2]);
		printf("Usage: colors <current_color> <new_color> <change_file> ...\n");
		return 0;
	};
	*argc -= 2;
	printf("original %s -> %s\n", c->str, r->str);
	return 1;
}
