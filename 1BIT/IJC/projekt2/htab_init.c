// htab_init.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026

#include <stdio.h>
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

htab_t *htab_init(size_t n){
    htab_t *ptr = malloc(sizeof(htab_t) + n*sizeof(struct htab_item *));
    if(ptr == NULL){
        fprintf(stderr, "Malloc failure\n");
        return NULL;
    }

    ptr->size = 0;
    ptr->arr_size = n;
    
    for (size_t i = 0; i<n; i++){
        ptr->arr[i] = NULL;
        
    }
    return ptr;

} 