// htab_lookup_add.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

htab_pair_t * htab_lookup_add(htab_t * t, htab_key_t key){
    size_t index = htab_hash_function(key) % t->arr_size;
    struct htab_item *item = t->arr[index];
    while (item != NULL){
        if (strcmp(item->pair.key, key) == 0){
            return &(item->pair);
        }
        item = item->next;
    }
    struct htab_item *ptr = malloc(sizeof(struct htab_item));
    if (ptr == NULL){
        fprintf(stderr, "Malloc failure\n");
        return NULL;
    }
    

    char *string = malloc(strlen(key)+1);
    if (string == NULL){
        free(ptr);
        fprintf(stderr, "Malloc failure \n");
        return NULL;
    }
    strcpy (string, key);
    ptr->pair.key = string;
    ptr->pair.value = 0;
    ptr->next = item;
    t->arr[index] = ptr;
    t->size++;
    return &(ptr->pair);
    

}
