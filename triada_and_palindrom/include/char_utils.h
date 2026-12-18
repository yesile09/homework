#ifndef CHAR_UTILS_H
#define CHAR_UTILS_H

#include <stdbool.h>
#include <wchar.h>

/* Проверяет, является ли символ латинской или русской буквой. */
bool IsLetter(wchar_t ch);

/* Переводит латинскую или русскую букву в нижний регистр. */
wchar_t ToLowerLetter(wchar_t ch);

#endif

