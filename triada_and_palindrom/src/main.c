#include "file_utils.h"
#include "palindrome.h"
#include "trigram.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

#define TOP_LIMIT 10

/* Настраивает UTF-8 локаль для корректной работы с широкими символами. */
static void InitLocale(void) {
    if (!setlocale(LC_ALL, "C.UTF-8")) {
        if (!setlocale(LC_ALL, "ru_RU.UTF-8")) {
            setlocale(LC_ALL, "");
        }
    }
}

int main(int argc, char **argv) {
    wchar_t *text = NULL;
    Trigram_Stat stat;

    InitLocale();
    if (argc != 2) {
        fwprintf(stderr, L"Использование: %s <путь_к_файлу>\n", argv[0]);
        return 1;
    }
    text = ReadFileWide(argv[1]);
    if (!text) {
        fwprintf(stderr, L"Ошибка открытия или чтения файла: %s\n", argv[1]);
        return 1;
    }
    PrintLongestPalindrome(text);
    stat = CollectTrigramStat(text);
    PrintTopTrigrams(&stat, TOP_LIMIT);
    FreeTrigramStat(&stat);
    free(text);
    return 0;
}

