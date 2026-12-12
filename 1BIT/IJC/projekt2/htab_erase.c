// htab_erase.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"
#include <stdbool.h>
#include <stdlib.h>

bool htab_erase(htab_t * t, htab_key_t key){
    size_t index = htab_hash_function(key) % t->arr_size;
    struct htab_item *item = t->arr[index];
    if (item != NULL){
        if (strcmp(item->pair.key, key) == 0){
            free((char *)item->pair.key);
            struct htab_item *tmp = item;
            t->arr[index] = item->next;
            free(tmp);
            t->size--;
            return true;  
        }
        while (item->next != NULL){
            if (strcmp(item->next->pair.key, key) == 0){
                free((char *)item->next->pair.key);
                struct htab_item *tmp = item->next;
                item->next = item->next->next;
                free(tmp);
                t->size--;
                return true;
                
            }
            item = item->next;
        }

    }
    
    return false;

}