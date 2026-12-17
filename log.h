#ifndef LOG_H
#define LOG_H

#include <stdio.h>

enum log_level {
    LOG_LOW,
    LOG_MEDIUM,
    LOG_HIGH,
};


void log(FILE *log_file, enum log_level level, char *fmt, ...);

#endif
