#include "file_utils.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Возвращает размер файла в байтах или -1 при ошибке. */
static long GetFileSize(FILE *file) {
    long size = 0;

    if (fseek(file, 0, SEEK_END) != 0) {
        return -1;
    }
    size = ftell(file);
    rewind(file);
    return size;
}

/* Декодирует один символ UTF-8 и возвращает число прочитанных байт. */
static size_t DecodeUtf8Char(const uint8_t *src, wchar_t *out) {
    if ((src[0] & 0x80) == 0) {
        *out = (wchar_t)src[0];
        return 1;
    }
    if ((src[0] & 0xE0) == 0xC0 && (src[1] & 0xC0) == 0x80) {
        *out = (wchar_t)(((src[0] & 0x1F) << 6) | (src[1] & 0x3F));
        return 2;
    }
    if ((src[0] & 0xF0) == 0xE0 && (src[1] & 0xC0) == 0x80 &&
        (src[2] & 0xC0) == 0x80) {
        *out = (wchar_t)(((src[0] & 0x0F) << 12) | ((src[1] & 0x3F) << 6) |
                         (src[2] & 0x3F));
        return 3;
    }
    *out = L' ';
    return 1;
}

/* Преобразует байтовый буфер UTF-8 в широкую строку wchar_t. */
static wchar_t *Utf8ToWide(const uint8_t *raw, size_t byteLen) {
    wchar_t *wide = malloc((byteLen + 1) * sizeof(wchar_t));
    size_t i = 0;
    size_t wIdx = 0;

    if (!wide) {
        return NULL;
    }
    while (i < byteLen) {
        i += DecodeUtf8Char(raw + i, &wide[wIdx++]);
    }
    wide[wIdx] = L'\0';
    return wide;
}

wchar_t *ReadFileWide(const char *fileName) {
    FILE *file = fopen(fileName, "rb");
    long byteSize = 0;
    uint8_t *raw = NULL;
    wchar_t *result = NULL;

    if (!file) {
        return NULL;
    }
    byteSize = GetFileSize(file);
    if (byteSize < 0) {
        fclose(file);
        return NULL;
    }
    raw = calloc((size_t)byteSize + 4, 1);
    if (!raw) {
        fclose(file);
        return NULL;
    }
    if (fread(raw, 1, (size_t)byteSize, file) != (size_t)byteSize) {
        free(raw);
        fclose(file);
        return NULL;
    }
    fclose(file);
    result = Utf8ToWide(raw, (size_t)byteSize);
    free(raw);
    return result;
}

