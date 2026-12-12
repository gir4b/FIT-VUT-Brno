// maxwordcount.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026

#include <stdio.h>
#include "htab_private.h"
#define SIZE_ARR 1021 //pocet slotov v hash tabulke
#define MAX_WORD_LENGTH 1023

int read_word(unsigned max, char s[max], FILE *f);
unsigned max = 0;

void maximum(htab_pair_t *pair){
    if (pair->value > max){
        max = pair->value;
    }
}
void print_max(htab_pair_t *pair){
    if(pair->value == max){
        printf("%s\t%u\n", pair->key, max);
    }
}
int main(){
    htab_t *table = htab_init(SIZE_ARR);
    if (table == NULL){
        fprintf(stderr, "htab_init failure\n");
        return 1;
    }
    char s[MAX_WORD_LENGTH];
    int length;
    
    while ((length = read_word(MAX_WORD_LENGTH, s, stdin)) != EOF){
        htab_pair_t *pair = htab_lookup_add(table, s);
        if (pair == NULL){
            fprintf(stderr, "htab_lookup_add failure\n");
            htab_free(table);
            return 1;
        }
        pair->value++;      
    }
    htab_for_each(table, maximum);

    htab_for_each(table, print_max);

    htab_free(table);

    return 0;


}