#include <stdio.h>
#include <stdint.h>

typedef union {
    uint64_t full;      
    struct {
        uint32_t low;   
        uint32_t high;  
    } parts;
} uint64_u;


typedef struct {
    uint64_t high;
    uint64_t low;
} uint128_t;

uint128_t karatsuba_128(uint64_t x, uint64_t y) {
    uint64_u ux, uy;
    ux.full = x;
    uy.full = y;

    uint32_t x1 = ux.parts.high;
    uint32_t x0 = ux.parts.low;
    uint32_t y1 = uy.parts.high;
    uint32_t y0 = uy.parts.low;

    uint64_t z0 = (uint64_t)x0 * y0;
    uint64_t z2 = (uint64_t)x1 * y1;
    uint64_t z1 = (uint64_t)(x0 + x1) * (y0 + y1) - z0 - z2;

    uint128_t res;
    res.low = z0 + (z1 << 32);
    uint64_t carry = (res.low < z0) ? 1 : 0; 
    res.high = z2 + (z1 >> 32) + carry;

    return res;
}

int main() {
    uint64_t a, b;

    printf("Enter two numbers:\n");
    scanf("%llu", &a); 
    scanf("%llu", &b);

    printf("Karatsuba 64-bit demo:\n");
    printf("a = %llu\n", (unsigned long long)a);
    printf("b = %llu\n", (unsigned long long)b);
    
    uint128_t result = karatsuba_128(a, b);
    
    printf("Result (128-bit): high = %llu, low = %llu\n", 
           (unsigned long long)result.high, 
           (unsigned long long)result.low);



    return 0;
}
