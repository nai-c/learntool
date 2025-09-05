#pragma once
#include <stdio.h>
#include <time.h>

#define INFO 1
#define WARNING 2
#define ERROR 3
#define FATAL 4

#define LOG(level, message) log(#level,#message, __FILE__, __LINE__)

static void log(char *level, char *message, char *file_name, int line)
{
    printf("[%s][%ld][%s][%s][%d]", level, time(NULL), message, file_name, line);
}