// tac.c
// Preložené prekladačom gcc 14.2.0
// Michal Jáger, Fakulta Informačných technológií VUT v Brne
// DU2, Príklad 1; 19. 4. 2026


#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LINE_SIZE 1024

typedef struct Node{
    struct Node *next;
    char *line;

} Node;

typedef struct {
    Node *head;
}List;

void list_init(List *l){
    l->head = NULL;
}

// vloženie riadku na prvé miesto v zozname
void list_ins_first(List *l, char *line){
    Node *ptr = l->head;
    l->head = malloc(sizeof(Node));
    if (l->head == NULL){
        fprintf(stderr, "malloc failure\n");
        exit(1);
    }
    l->head->next = ptr;
    l->head->line = line;
    
}

//vypísanie zoznamu riadkov.
//ak riadok neobsahuje new_line, vypíše ho na konci
void list_print(List *l){
    Node *ptr = l->head;

    while (ptr != NULL){
        printf("%s", ptr->line);
        if (strchr(ptr->line, '\n') == NULL){
            printf("\n");
        }
        ptr = ptr->next;
    }
}

//spočítanie prvkov zoznamu
int list_size(List *l){
    int count = 0;
    Node *ptr = l->head;
    while(ptr != NULL){
        count++;
        ptr = ptr->next;
    }
    return count;
}

//uvolnenie pamati zoznamu
void list_free(List *l){
    Node *ptr = l->head;
    while (ptr != NULL){
        Node *ptr2 = ptr->next;
        free(ptr->line);
        free(ptr);
        
        ptr = ptr2;
    }
}



int main(int argc, char *argv[]){

    //spracovanie vstupov
    int lines_count = -1;
    if (argc >= 3){
        lines_count = atoi(argv[2]);
    }
    char *file_name = NULL;
    if (argc == 2 || argc == 4){
        file_name = argv[argc-1]; 
    }


    //príprava súboru
    FILE *file;
    if (file_name == NULL){
        file = stdin;
    }
    else{
        file = fopen(file_name, "r");
        if (file == NULL){
            fprintf(stderr, "Cannot open file\n");
            exit(1);
        }
    }

    //prepísanie riadokv súboru do pamati
    //kontrola počtu riadkov, kontrola dĺžky riadkov
    List l;
    list_init(&l);
    int long_line = 0;
    char buffer[LINE_SIZE];
    while(fgets(buffer, LINE_SIZE, file) != NULL){
        if (strchr(buffer, '\n') == NULL && !feof(file)){
            if (long_line == 0){
                fprintf(stderr, "Too long line\n");
                long_line = 1;
            }
            int c;
            while((c = fgetc(file)) != '\n' && c != EOF);
        }
        
        char *line = malloc(strlen(buffer)+1);
        if (line == NULL){
            fprintf(stderr, "malloc failure\n");
            exit(1);
        }
        strcpy(line, buffer);
        list_ins_first(&l, line);
        lines_count--;
        if(lines_count == 0){
            break;
        }        
    }
    if (file != stdin){
        fclose(file);
    }

    list_print(&l);
    list_free(&l);
    return 0;

}