// htab_find.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"
#include <string.h>

htab_pair_t * htab_find(const htab_t * t, htab_key_t key){
    size_t index = htab_hash_function(key) % t->arr_size;
    struct htab_item *item = t->arr[index];
    while (item != NULL){
        if (strcmp(item->pair.key, key) == 0){
            return &(item->pair);
        }
        item = item->next;
    }
    return NULL;


}