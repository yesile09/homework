#include "trigram.h"
#include "char_utils.h"
#include <stdio.h>
#include <stdlib.h>

/* Добавляет триграмму в массив или увеличивает счётчик существующей. */
static void AddTrigram(Trigram_Stat *stat, const wchar_t *tri) {
    Trigram *resized = NULL;

    stat->totalTrigrams++;
    for (size_t i = 0; i < stat->uniqueCount; i++) {
        if (wcscmp(stat->items[i].chars, tri) == 0) {
            stat->items[i].count++;
            return;
        }
    }
    if (stat->uniqueCount == stat->capacity) {
        stat->capacity = (stat->capacity == 0) ? 16 : stat->capacity * 2;
        resized = realloc(stat->items, stat->capacity * sizeof(Trigram));
        if (!resized) {
            return;
        }
        stat->items = resized;
    }
    wcscpy(stat->items[stat->uniqueCount].chars, tri);
    stat->items[stat->uniqueCount].count = 1;
    stat->items[stat->uniqueCount].percent = 0.0;
    stat->uniqueCount++;
}

/* Вычисляет процентную долю для каждой уникальной триграммы. */
static void ComputePercentages(Trigram_Stat *stat) {
    if (stat->totalTrigrams == 0) {
        return;
    }
    for (size_t i = 0; i < stat->uniqueCount; i++) {
        stat->items[i].percent =
            (double)stat->items[i].count * 100.0 / (double)stat->totalTrigrams;
    }
}

/* Компаратор для сортировки триграмм по убыванию частоты. */
static int CompareTrigrams(const void *a, const void *b) {
    const Trigram *first = (const Trigram *)a;
    const Trigram *second = (const Trigram *)b;

    if (second->count > first->count) {
        return 1;
    }
    if (second->count < first->count) {
        return -1;
    }
    return wcscmp(first->chars, second->chars);
}

Trigram_Stat CollectTrigramStat(const wchar_t *text) {
    Trigram_Stat stat = {NULL, 0, 0, 0};
    wchar_t window[4] = {0};
    size_t winLen = 0;

    for (size_t i = 0; text[i] != L'\0'; i++) {
        if (!IsLetter(text[i])) {
            winLen = 0;
            continue;
        }
        if (winLen < 3) {
            window[winLen++] = ToLowerLetter(text[i]);
        } else {
            window[0] = window[1];
            window[1] = window[2];
            window[2] = ToLowerLetter(text[i]);
        }
        if (winLen == 3) {
            window[3] = L'\0';
            AddTrigram(&stat, window);
        }
    }
    ComputePercentages(&stat);
    return stat;
}

void PrintTopTrigrams(Trigram_Stat *stat, size_t topN) {
    size_t limit = (stat->uniqueCount < topN) ? stat->uniqueCount : topN;

    qsort(stat->items, stat->uniqueCount, sizeof(Trigram), CompareTrigrams);
    wprintf(L"Топ-%zu популярных триграмм:\n", limit);
    for (size_t i = 0; i < limit; i++) {
        wprintf(L"%zu) %ls %zu %.0f%%\n", i + 1, stat->items[i].chars,
                stat->items[i].count, stat->items[i].percent);
    }
}

void FreeTrigramStat(Trigram_Stat *stat) {
    free(stat->items);
    stat->items = NULL;
    stat->uniqueCount = 0;
    stat->capacity = 0;
    stat->totalTrigrams = 0;
}

