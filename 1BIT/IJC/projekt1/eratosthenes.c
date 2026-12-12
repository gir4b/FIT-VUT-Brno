// eratosthenes.c
// Řešení IJC_DU1, příklad b), 24. 3. 2026
// Autor: gir4b, FIT
// Přeloženo: gcc 14.2
#include "bitarray.h"
#include <math.h>

void Eratosthenes(bitarray_t pole)
{
    bitarray_fill(pole, 1);
    bitarray_setbit(pole, 0, 0);
    bitarray_setbit(pole, 1, 0);

    for (unsigned long i = 2; i < (unsigned long)sqrt((double)bitarray_size(pole)); i++)
    {
        if (bitarray_getbit(pole, i) == 1)
        {
            for (unsigned long j = 2; j * i < bitarray_size(pole); j++)
            {
                bitarray_setbit(pole, i * j, 0);
            }
        }
    }
}