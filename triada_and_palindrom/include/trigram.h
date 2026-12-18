#ifndef TRIGRAM_H
#define TRIGRAM_H

#include <stddef.h>
#include <wchar.h>

typedef struct {
    wchar_t chars[4];
    size_t count;
    double percent;
} Trigram;

typedef struct {
    Trigram *items;
    size_t uniqueCount;
    size_t capacity;
    size_t totalTrigrams;
} Trigram_Stat;

/* Собирает статистику триграмм из текста. */
Trigram_Stat CollectTrigramStat(const wchar_t *text);

/* Сортирует и выводит топ-N популярных триграмм. */
void PrintTopTrigrams(Trigram_Stat *stat, size_t topN);

/* Освобождает память, выделенную под статистику. */
void FreeTrigramStat(Trigram_Stat *stat);

#endif

