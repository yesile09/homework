#include <stdio.h>
#include <math.h>
#include <float.h>

static double compute(unsigned long long k)
{
    long double base = (long double)k;
    long double arg  = log1pl(1.0L / base);
    long double res  = expl(base * arg);
    return (double)res;
}

int main(void)
{
    const char *sep = "+-------------------+---------------------+---------------------+------------+";

    puts(sep);
    printf("| %-17s | %-19s | %-19s | %-10s |\n",
           "n", "(1+1/n)^n", "e", "delta");
    puts(sep);

    unsigned long long n = 1;
    while (1) {
        double approx = compute(n);
        double diff   = M_E - approx;

        printf("| %17llu | %19.15f | %19.15f | %10.3e |\n",
               n, approx, M_E, diff);

        if (fabs(diff) < DBL_EPSILON)
            break;

        n *= 10;
    }

    puts(sep);
    return 0;
}
