// bitarray.h
// Řešení IJC_DU1, příklad b), 24. 3. 2026
// Autor: gir4b, FIT
// Přeloženo: gcc 14.2

#ifndef BITARRAY_H
#define BITARRAY_H

#include <limits.h>
#include <assert.h>
#include "error.h"
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned long *bitarray_t;
typedef unsigned long bitarray_index_t;

#define bitarray_create(jmeno_pole, velikost)                                         \
    static_assert((velikost) > 0, "array size must be greather than 0");              \
    unsigned long jmeno_pole[(((velikost) + (CHAR_BIT * sizeof(unsigned long)) - 1) / \
                              (CHAR_BIT * sizeof(unsigned long))) +                   \
                             1] = {(velikost), 0}

#define bitarray_alloc(jmeno_pole, velikost)                                                     \
    assert((velikost) > 0);                                                                      \
    unsigned long *jmeno_pole = calloc(((((velikost) + (CHAR_BIT * sizeof(unsigned long)) - 1) / \
                                         (CHAR_BIT * sizeof(unsigned long))) +                   \
                                        1),                                                      \
                                       (sizeof(unsigned long)));                                 \
    if (jmeno_pole == NULL)                                                                      \
    {                                                                                            \
        error_exit("bitarray_alloc: Chyba alokace pameti");                                      \
    };                                                                                           \
    jmeno_pole[0] = (velikost);

#ifdef USE_INLINE
inline void bitarray_free(bitarray_t jmeno_pole)
{
    free(jmeno_pole);
}
inline unsigned long bitarray_size(bitarray_t jmeno_pole)
{
    return jmeno_pole[0];
}
inline void bitarray_fill(bitarray_t jmeno_pole, bool bool_vyraz)
{
    for (bitarray_index_t i = 1; i < ((((jmeno_pole)[0]) + (CHAR_BIT * sizeof(unsigned long)) - 1) /
                                      (CHAR_BIT * sizeof(unsigned long))) +
                                         1;
         i++)
    {
        (jmeno_pole)[i] = (bool_vyraz) ? ~0UL : 0UL;
    }
}
#ifndef NO_CHECK
inline void bitarray_setbit(bitarray_t jmeno_pole, bitarray_index_t index, bool bool_vyraz)
{
    (((index) >= (jmeno_pole)[0]) ? (error_exit("bitarray_setbit: Index %lu mimo rozsah 0..%lu",
                                                (unsigned long)index, (unsigned long)(jmeno_pole[0]) - 1),
                                     0)
                                  : ((bool_vyraz) ? ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) |=
                                                     (1UL << ((index) % (CHAR_BIT * sizeof(unsigned long)))))
                                                  : ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) &=
                                                     ~(1UL << ((index) % (CHAR_BIT * sizeof(unsigned long)))))));
}

inline unsigned long bitarray_getbit(bitarray_t jmeno_pole, bitarray_index_t index)
{
    return ((index) >= (jmeno_pole)[0]) ? (error_exit("bitarray_getbit: Index %lu mimo rozsah 0..%lu",
                                                      (unsigned long)index, (unsigned long)(jmeno_pole[0]) - 1),
                                           0)
                                        : (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1] >> ((index) % ((CHAR_BIT) * sizeof(unsigned long))) & 1UL);
}
#else
inline void bitarray_setbit(bitarray_t jmeno_pole, bitarray_index_t index, bool bool_vyraz)
{
    ((bool_vyraz) ? (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) |=
                    (1UL << ((index) % (CHAR_BIT * sizeof(unsigned long))))
                  : ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) &=
                     ~(1UL << ((index) % (CHAR_BIT * sizeof(unsigned long))))));
}

inline unsigned long bitarray_getbit(bitarray_t jmeno_pole, bitarray_index_t index)
{
    return (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1] >> ((index) % ((CHAR_BIT) * sizeof(unsigned long))) & 1UL);
}

#endif

#else
#define bitarray_free(jmeno_pole) (free(jmeno_pole))

#define bitarray_size(jmeno_pole) ((jmeno_pole)[0])

#define bitarray_fill(jmeno_pole, bool_vyraz)                                                        \
    for (bitarray_index_t i = 1; i < ((((jmeno_pole)[0]) + (CHAR_BIT * sizeof(unsigned long)) - 1) / \
                                      (CHAR_BIT * sizeof(unsigned long))) +                          \
                                         1;                                                          \
         i++)                                                                                        \
    {                                                                                                \
        (jmeno_pole)[i] = (bool_vyraz) ? ~0UL : 0UL;                                                 \
    }

#ifndef NO_CHECK
#define bitarray_setbit(jmeno_pole, index, bool_vyraz)                                                                   \
    (((index) >= (jmeno_pole)[0]) ? (error_exit("bitarray_setbit: Index %lu mimo rozsah 0..%lu",                         \
                                                (unsigned long)index, (unsigned long)(jmeno_pole[0]) - 1),               \
                                     0)                                                                                  \
                                  : ((bool_vyraz) ? ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) |= \
                                                     (1UL << ((index) % (CHAR_BIT * sizeof(unsigned long)))))            \
                                                  : ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) &= \
                                                     ~(1UL << ((index) % (CHAR_BIT * sizeof(unsigned long)))))))

#define bitarray_getbit(jmeno_pole, index)                                                                 \
    (((index) >= (jmeno_pole)[0]) ? (error_exit("bitarray_getbit: Index %lu mimo rozsah 0..%lu",           \
                                                (unsigned long)index, (unsigned long)(jmeno_pole[0]) - 1), \
                                     0)                                                                    \
                                  : (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1] >> ((index) % ((CHAR_BIT) * sizeof(unsigned long))) & 1UL))
#else
#define bitarray_setbit(jmeno_pole, index, bool_vyraz)                                   \
    ((bool_vyraz) ? (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) |=  \
                    (1UL << ((index) % (CHAR_BIT * sizeof(unsigned long))))              \
                  : ((jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1]) &= \
                     ~(1UL << ((index) % (CHAR_BIT * sizeof(unsigned long))))))

#define bitarray_getbit(jmeno_pole, index) \
    (jmeno_pole[(index) / ((CHAR_BIT) * sizeof(unsigned long)) + 1] >> ((index) % ((CHAR_BIT) * sizeof(unsigned long))) & 1UL)

#endif

#endif
#endif