#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct student
{
    char op;
    char jmeno1[33];
    char jmeno2[33];
    char jmeno3[33];
} student;


// Chybovy vystup
void chyba(student *sum)
{
    printf("Nespravny vstup.\n");
    free(sum);
    exit(1);
}


// Porovnani dvou slov bez ohledu na velikost pismen
int StejneSlovo(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}


// Pocet jmen studenta
int PocetJmen(const student *s)
{
    int count = 1;

    if (s->jmeno2[0] != '\0')
        count++;

    if (s->jmeno3[0] != '\0')
        count++;

    return count;
}


// Vrati jmeno podle indexu
const char *Jmeno(const student *s, int index)
{
    if (index == 0)
        return s->jmeno1;

    if (index == 1)
        return s->jmeno2;

    return s->jmeno3;
}


// Porovnani studentu bez ohledu na poradi jmen
int StejnyStudent(const student *a, const student *b)
{
    int countA = PocetJmen(a);
    int countB = PocetJmen(b);

    if (countA != countB)
        return 0;

    int used[3] = {0, 0, 0};

    for (int i = 0; i < countA; i++)
    {
        int found = 0;

        for (int j = 0; j < countB; j++)
        {
            if (!used[j] &&
                StejneSlovo(Jmeno(a, i), Jmeno(b, j)))
            {
                used[j] = 1;
                found = 1;
                break;
            }
        }

        if (!found)
            return 0;
    }

    return 1;
}


// Nacteni jednoho radku
void NactiRadek(char *line, student *current, student *sum)
{
    if (line[0] != 'R' && line[0] != 'P')
        chyba(sum);

    if (line[1] != ':' || line[2] != ' ')
        chyba(sum);

    current->op = line[0];

    current->jmeno2[0] = '\0';
    current->jmeno3[0] = '\0';

    char *names[3] = {
        current->jmeno1,
        current->jmeno2,
        current->jmeno3
    };

    char *p = line + 3;

    for (int i = 0; i < 3; i++)
    {
        if (*p == '\0' || *p == ' ')
            chyba(sum);

        int len = 0;

        while (*p != '\0' && *p != ' ')
        {
            if (isspace((unsigned char)*p))
                chyba(sum);

            if (len >= 32)
                chyba(sum);

            names[i][len++] = *p;
            p++;
        }

        names[i][len] = '\0';

        if (*p == '\0')
            return;

        p++;

        if (*p == '\0' || *p == ' ')
            chyba(sum);
    }

    if (*p != '\0')
        chyba(sum);
}


// Vypis studenta v puvodnim formatu
void VypisStudenta(const student *s)
{
    printf("%s", s->jmeno1);

    if (s->jmeno2[0] != '\0')
        printf(" %s", s->jmeno2);

    if (s->jmeno3[0] != '\0')
        printf(" %s", s->jmeno3);

    printf("\n");
}


// Kontrola, jestli student uz existuje ve stejne skupine
// Kontrolujeme pouze predchozi zaznamy
int ExistujeStejny(const student *sum, int index)
{
    for (int i = 0; i < index; i++)
    {
        if (sum[i].op == sum[index].op &&
            StejnyStudent(&sum[i], &sum[index]))
            return 1;
    }

    return 0;
}


// Kontrola, jestli student existuje v opacne skupine
int ExistujeOpacny(const student *sum, int len, int index)
{
    char op;

    if (sum[index].op == 'R')
        op = 'P';
    else
        op = 'R';

    for (int i = 0; i < len; i++)
    {
        if (sum[i].op == op &&
            StejnyStudent(&sum[i], &sum[index]))
            return 1;
    }

    return 0;
}


int main(void)
{
    student *sum = NULL;

    int len = 0;
    int cap = 0;

    int seenP = 0;

    student current;
    char line[256];

    // Nacitani vstupu
    while (fgets(line, sizeof(line), stdin))
    {
        // Kontrola prilis dlouheho radku
        if (strchr(line, '\n') == NULL)
        {
            int c = getchar();

            if (c != EOF)
            {
                while (c != '\n' && c != EOF)
                    c = getchar();

                chyba(sum);
            }
        }

        // Odstraneni konce radku
        size_t lineLen = strlen(line);

        if (lineLen > 0 && line[lineLen - 1] == '\n')
            line[--lineLen] = '\0';

        if (lineLen > 0 && line[lineLen - 1] == '\r')
            line[--lineLen] = '\0';


        // Kontrola poradi R a P
        if (line[0] == 'P')
            seenP = 1;

        if (line[0] == 'R' && seenP)
            chyba(sum);


        // Nacteni studenta
        NactiRadek(line, &current, sum);


        // Zmena velikosti dynamickeho pole
        if (len == cap)
        {
            int newCap = cap == 0 ? 1 : cap * 2;

            student *tmp = (student *)realloc(
                sum,
                (size_t)newCap * sizeof(student)
            );

            if (tmp == NULL)
                chyba(sum);

            sum = tmp;
            cap = newCap;
        }

        // Ulozeni studenta
        sum[len++] = current;
    }


    // Vypis nepritomnych studentu
    printf("Nepritomni:\n");

    for (int i = 0; i < len; i++)
    {
        if (sum[i].op == 'R' &&
            !ExistujeOpacny(sum, len, i) &&
            !ExistujeStejny(sum, i))
        {
            VypisStudenta(&sum[i]);
        }
    }


    // Vypis studentu bez registrace
    printf("Bez registrace:\n");

    for (int i = 0; i < len; i++)
    {
        if (sum[i].op == 'P' &&
            !ExistujeOpacny(sum, len, i) &&
            !ExistujeStejny(sum, i))
        {
            VypisStudenta(&sum[i]);
        }
    }


    free(sum);

    return 0;
}