#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// free returned string
char *file_name(const char *path) {
	if (path == NULL)
		return NULL;
	int len = strlen(path);
	int i = len;
	for (i = len; i >= 0; i--)
		if (path[i] == '/')
			break;
	char *s;
	size_t size;
	if (i == len)
		size = len + 1;
	else
		size = len + 1 - i;
	s = (char *)malloc(sizeof(char) * size);
	if (s == NULL)
        return NULL;
	if (i)
		i++;
	strcpy(s, path + i);
    FILE *fp = fopen(s, "r");
	return s;
}

// free returned string
char *file_dir(const char *path) {
	if (path == NULL)
		return NULL;
	int len = strlen(path);
	int i = len;
	for (i = len; i >= 0; i--)
		if (path[i] == '/')
			break;
    if (i == 0)
        return NULL;
	char *s;
	size_t size;
	if (i == len)
		size = len + 1;
	else
		size = i + 1;
	s = (char *)malloc(sizeof(char) * size);
	if (s == NULL)
        return NULL;
	strncpy(s, path, size);
    s[size-1] = '\0';
	return s;
}

int main(int argc, char **argv) {
	FILE *fp;
	FILE *tfp;

    if ((fp = fopen(argv[1], "r")) == NULL) {
        printf("couldn't open %s\n", argv[1]);
        return 1;
    }

    if ((tfp = tmpfile()) == NULL) {
        fclose(fp);
        printf("tmp file creation error\n");
        return 1;
    }

    int c;
    while ((c = fgetc(fp)) != EOF)
        fputc(c, tfp);
    fputc('\n', tfp);
    rewind(fp);
    while ((c = fgetc(fp)) != EOF)
        fputc(c, tfp);

    fclose(fp);
    rewind(tfp);

    if ((fp = fopen(argv[1], "w")) == NULL) {
        printf("couldn't open %s\n", argv[1]);
        fclose(tfp);
        return 1;
    }

    while ((c = fgetc(tfp)) != EOF)
        fputc(c, fp);

    fclose(fp);
    fclose(tfp);

	return 0;
}
