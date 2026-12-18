#include "palindrome.h"
#include "char_utils.h"
#include <stddef.h>
#include <stdio.h>

/* Сдвигает указатель влево к ближайшей букве. */
static ptrdiff_t StepLeft(const wchar_t *text, ptrdiff_t pos) {
    while (pos >= 0 && !IsLetter(text[pos])) {
        pos--;
    }
    return pos;
}

/* Сдвигает указатель вправо к ближайшей букве. */
static ptrdiff_t StepRight(const wchar_t *text, ptrdiff_t pos, ptrdiff_t len) {
    while (pos < len && !IsLetter(text[pos])) {
        pos++;
    }
    return pos;
}

/* Расширяет границы палиндрома от заданного центра и обновляет максимум. */
static void ExpandCenter(const wchar_t *text, ptrdiff_t len, ptrdiff_t left,
                         ptrdiff_t right, ptrdiff_t *bestStart,
                         size_t *bestLetterCount, size_t *bestSpan) {
    size_t letterCount = 0;

    while (left >= 0 && right < len) {
        left = StepLeft(text, left);
        right = StepRight(text, right, len);
        if (left < 0 || right >= len) {
            break;
        }
        if (ToLowerLetter(text[left]) != ToLowerLetter(text[right])) {
            break;
        }
        letterCount += (left == right) ? 1 : 2;
        if (letterCount > *bestLetterCount) {
            *bestLetterCount = letterCount;
            *bestStart = left;
            *bestSpan = (size_t)(right - left + 1);
        }
        left--;
        right++;
    }
}

void PrintLongestPalindrome(const wchar_t *text) {
    ptrdiff_t len = (ptrdiff_t)wcslen(text);
    ptrdiff_t bestStart = 0;
    size_t bestLetterCount = 0;
    size_t bestSpan = 0;

    for (ptrdiff_t i = 0; i < len; i++) {
        ExpandCenter(text, len, i, i, &bestStart, &bestLetterCount, &bestSpan);
        ExpandCenter(text, len, i, i + 1, &bestStart, &bestLetterCount,
                     &bestSpan);
    }
    if (bestSpan > 0) {
        wprintf(L"Самый длинный палиндром: %.*ls\n\n", (int)bestSpan,
                text + bestStart);
    } else {
        wprintf(L"Палиндромы не найдены.\n\n");
    }
}

