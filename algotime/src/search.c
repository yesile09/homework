#include "search.h"

int LinearSearch(const int* data, int count, int key, Comparator cmp)
{
    // Просто просматриваем элементы по порядку.
    for (int i = 0; i < count; ++i)
    {
        // Компаратор вернул 0 -- элементы равны, ключ найден.
        if (cmp(&data[i], &key) == 0)
        {
            return i;
        }
    }
    // Дошли до конца и не нашли.
    return -1;
}

int BinarySearch(const int* data, int count, int key, Comparator cmp)
{
    // Искомый элемент (если он есть) лежит в data[low..high].
    int low = 0;
    int high = count - 1;
    while (low <= high)
    {
        // Середина отрезка; такая запись не переполняется при больших low.
        int middle = low + (high - low) / 2;
        int result = cmp(&data[middle], &key);
        if (result == 0)
        {
            return middle;
        }
        if (result < 0)
        {
            // Средний элемент меньше ключа -- ищем в правой половине.
            low = middle + 1;
        }
        else
        {
            // Средний элемент больше ключа -- ищем в левой половине.
            high = middle - 1;
        }
    }
    return -1;
}
