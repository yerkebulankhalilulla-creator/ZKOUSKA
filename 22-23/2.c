#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

typedef struct student
{
    char op;
    char jmeno1[33];
    char jmeno2[33];
    char jmeno3[33];
} student;

void chyba(student *sum)
{
    printf("Nespravny vstup.\n");
    free(sum);
    exit(1);
}

int main()
{
    student *sum = NULL;
    int len = 0;
    int cap = 1;

    int seenP = 0;

    student current;
    char line[256];

    while (fgets(line, sizeof(line), stdin))
    {
        // Kontrola operace
        if (line[0] != 'P' && line[0] != 'R')
            chyba(sum);

        current.op = line[0];

        // Kontrola pořadí R a P
        if (current.op == 'R' && seenP == 1)
            chyba(sum);

        if (current.op == 'P')
            seenP = 1;

        // Kontrola formátu
        if (line[1] != ':')
            chyba(sum);

        if (line[2] != ' ')
            chyba(sum);

        if (line[3] == '\n' || line[3] == '\0')
            chyba(sum);

        // Vymazání nepovinných jmen
        current.jmeno2[0] = '\0';
        current.jmeno3[0] = '\0';

        // První jméno
        char *token = strtok(line + 3, " \n");

        if (token == NULL || strlen(token) > 32)
            chyba(sum);

        strcpy(current.jmeno1, token);

        // Druhé jméno
        token = strtok(NULL, " \n");

        if (token != NULL)
        {
            if (strlen(token) > 32)
                chyba(sum);

            strcpy(current.jmeno2, token);
        }

        // Třetí jméno
        token = strtok(NULL, " \n");

        if (token != NULL)
        {
            if (strlen(token) > 32)
                chyba(sum);

            strcpy(current.jmeno3, token);
        }

        // Kontrola čtvrtého jména
        token = strtok(NULL, " \n");

        if (token != NULL)
            chyba(sum);

        // Uložení do dynamického pole
        if (len == cap)
        {
            cap *= 2;

            student *tmp = realloc(sum, cap * sizeof(student));

            if (tmp == NULL)
                chyba(sum);

            sum = tmp;
        }

        sum[len++] = current;
    }

    free(sum);
    return 0;
} 