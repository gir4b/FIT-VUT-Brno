// io.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 2; 25. 4. 2026
#include <stdio.h>
#include <ctype.h>

int read_word(unsigned max, char s[max], FILE * f){
    int c;
    int cond = 0;
    int counter = 0;
    static int warned = 0;
    while((c = fgetc(f)) != EOF){

        if(!isspace(c)){
            s[counter] = c;
            counter ++;
            cond = 1;

        }
        else if(cond == 1){
            s[counter] = '\0';
            return counter;
        }
        if (counter == max-1){
            if (!warned){
                fprintf(stderr, "Warning: word too long\n");
                warned = 1;
            }
            
            s[counter] = '\0';
            while((c = fgetc(f)) != EOF && !isspace(c));

            return counter;
        }

    }
    if (cond == 1){
        s[counter] = '\0';
        return counter;
    }
    return EOF;

}