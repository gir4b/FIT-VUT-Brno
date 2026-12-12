// htab_clear.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"
#include <stdlib.h>

void htab_clear(htab_t * t){
    for(size_t i = 0; i<t->arr_size; i++){
        struct htab_item *item = t->arr[i];
        while (item != NULL){
            free((char *)item->pair.key);
            struct htab_item *tmp = item->next;
            free(item);
            item = tmp;
        }
        t->arr[i] = NULL;
    }
    t->size = 0;
}