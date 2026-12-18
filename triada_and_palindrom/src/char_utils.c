#include "char_utils.h"

bool IsLetter(wchar_t ch) {
    if ((ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z')) {
        return true;
    }
    if ((ch >= L'А' && ch <= L'Я') || (ch >= L'а' && ch <= L'я')) {
        return true;
    }
    return (ch == L'Ё' || ch == L'ё');
}

wchar_t ToLowerLetter(wchar_t ch) {
    if (ch >= L'A' && ch <= L'Z') {
        return ch + (L'a' - L'A');
    }
    if (ch >= L'А' && ch <= L'Я') {
        return ch + (L'а' - L'А');
    }
    if (ch == L'Ё') {
        return L'ё';
    }
    return ch;
}

