// htab_for_each.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"

void htab_for_each(const htab_t * t, void (*f)(htab_pair_t *data)){
    for(size_t i = 0; i<t->arr_size; i++){
        struct htab_item *item = t->arr[i];
        while (item != NULL){
            f(&item->pair);
            item = item->next;
        }
    }

}
