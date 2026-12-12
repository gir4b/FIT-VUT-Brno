// htab_free.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include "htab_private.h"
#include <stdlib.h>

void htab_free(htab_t * t){
    htab_clear(t);
    free(t);
}