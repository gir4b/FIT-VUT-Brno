// no-comment.c
// Řešení IJC_DU1, příklad b), 22. 3. 2026
// Autor: gir4b, FIT
// Přeloženo: gcc 14.2
#include <stdio.h>
#include "error.h"

void remove_comments(FILE *file)
{
    int state = 0;
    int nchar;
    while ((nchar = fgetc(file)) != EOF)
    {
        switch (state)
        {
        case 0:
            if (nchar == '/')
            {
                state = 1;
            }
            else if (nchar == '"')
            {
                state = 4;
                putchar('"');
            }
            else if (nchar == '\'')
            {
                state = 7;
                putchar('\'');
            }
            else
            {
                putchar(nchar);
            }
            break;
        case 1:

            if (nchar == '/')
            {
                state = 6;
            }
            else if (nchar == '*')
            {
                state = 2;
            }
            else
            {
                state = 0;
                putchar('/');
                putchar(nchar);
            }
            break;
        case 2:
            if (nchar == '*')
            {
                state = 3;
            }
            break;
        case 3:
            if (nchar == '/')
            {
                state = 0;
                putchar(' ');
            }
            else if (nchar != '*')
            {
                state = 2;
            }
            break;
        case 4:
            if (nchar == '\\')
            {
                state = 5;
                putchar('\\');
            }
            else if (nchar == '"')
            {
                state = 0;
                putchar('"');
            }
            else
            {
                putchar(nchar);
            }
            break;
        case 5:
            state = 4;
            putchar(nchar);
            break;

        case 6:
            if (nchar == '\n')
            {
                state = 0;
                putchar('\n');
            }
            break;
        case 7:
            if (nchar == '\'')
            {
                putchar('\'');
                state = 0;
            }
            else if (nchar == '\\')
            {
                state = 8;
                putchar('\\');
            }
            else
            {
                putchar(nchar);
            }
            break;
        case 8:
            state = 7;
            putchar(nchar);
            break;
        }
    }
    if (state != 0)
    {
        error_exit("Wrong input");
    }
}
int main(int argc, char *argv[])
{
    FILE *file;
    if (argc == 2)
    {
        file = fopen(argv[1], "r");
        if (file == NULL)
        {
            error_exit("Can not open file '%s'", argv[1]);
        }
    }
    else
    {
        file = stdin;
    }
    remove_comments(file);
    if (file != stdin)
    {
        fclose(file);
    }
    return 0;
}
