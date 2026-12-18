#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <wchar.h>

/* Считывает весь файл в динамическую широкую строку. */
wchar_t *ReadFileWide(const char *fileName);

#endif

