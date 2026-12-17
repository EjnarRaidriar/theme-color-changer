#include <stdio.h>
#include <time.h>

int main() {
    time_t t = time(NULL);
    struct tm *local = localtime(&t);
    char buf[64];
    strftime(buf, sizeof(buf), "%H:%M:%S %d-%m-%Y", local);
    printf("%s\n", buf);
    return 0;
}
