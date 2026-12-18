#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define DEFINE_CMP(type, name)\
    static int name(const void *a, const void *b) {\
        type x = *(const type*)a;\
        type y = *(const type*)b;\
        return (x > y) - (x < y);\
    }

DEFINE_CMP(int, cmp_int)
DEFINE_CMP(double, cmp_double)
DEFINE_CMP(float, cmp_float)


#define SORT(arr, memb, type)\
    qsort((arr), (memb), sizeof(type),\
          _Generic((arr),\
              int*: cmp_int,\
              double*: cmp_double,\
              float*: cmp_float\
          ))

#define sort_integer(arr, memb) SORT(arr, memb, int)
#define sort_double(arr, memb)  SORT(arr, memb, double)
#define sort_float(arr, memb)   SORT(arr, memb, float)

void print_int(int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

void print_double(double *arr, size_t n) {
    for (size_t i = 0; i < n; i++) printf("%.2f ", arr[i]);
    printf("\n");
}

void print_float(float *arr, size_t n) {
    for (size_t i = 0; i < n; i++) printf("%.2f ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(NULL));
    size_t n = 10;


    int arr_int[10];
    for (int i = 0; i < n; i++) arr_int[i] = rand() % 100;
    printf("Int before: "); print_int(arr_int, n);
    sort_integer(arr_int, n);
    printf("Int after:  "); print_int(arr_int, n);
    printf("\n");


    double arr_double[10];
    for (int i = 0; i < n; i++) arr_double[i] = (double)(rand() % 1000) / 10.0;
    printf("Double before: "); print_double(arr_double, n);
    sort_double(arr_double, n);
    printf("Double after:  "); print_double(arr_double, n);
    printf("\n");

    float arr_float[10];
    for (int i = 0; i < n; i++) arr_float[i] = (float)(rand() % 1000) / 10.0f;
    printf("Float before: "); print_float(arr_float, n);
    sort_float(arr_float, n);
    printf("Float after:  "); print_float(arr_float, n);

    return 0;
}
