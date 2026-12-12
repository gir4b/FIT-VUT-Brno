// primes.c
// Řešení IJC_DU1, příklad b), 24. 3. 2026
// Autor: gir4b, FIT
// Přeloženo: gcc 14.2

#include <stdio.h>
#include <time.h>
#include "bitarray.h"

#define N 444000000
void Eratosthenes(bitarray_t pole);

int main(void)
{
    clock_t start = clock();
    bitarray_create(pole, N);
    Eratosthenes(pole);

    unsigned long posledne[10];
    int count = 0;
    for (unsigned long i = N - 1; i >= 2 && count < 10; i--)
    {
        if (bitarray_getbit(pole, i) == 1)
        {
            count++;
            posledne[10 - count] = i;
        }
    }
    for (int i = 0; i < 10; i++)
    {
        printf("%lu\n", posledne[i]);
    }

    fprintf(stderr, "Time=%.3g\n", (double)(clock() - start) / CLOCKS_PER_SEC);
    return 0;
}
