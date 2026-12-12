// htab_bucket_count.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026

#include "htab_private.h"

size_t htab_bucket_count(const htab_t * t){
    return t->arr_size;
}