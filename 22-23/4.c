#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct zboz
{
    char ean[101];
    long long pocet;
} zboz;

void chyba(zboz *sum)
{
    printf("Nespravny vstup.\n");
    free(sum);
    exit(1);
}

int CheckV(char *ean)
{
    int len = strlen(ean);

    if (len < 5 || len > 100)
        return 0;

    for (int i = 0; i < len; ++i)
    {
        if (ean[i] < '0' || ean[i] > '9')
            return 0;
    }

    return 1;
}

int Find(zboz *sum, int len, char *ean)
{
    for (int i = 0; i < len; ++i)
    {
        if (strcmp(sum[i].ean, ean) == 0)
            return i;
    }

    return -1;
}

int main()
{
    zboz *sum = NULL;
    int len = 0;
    char op;
    zboz current;

    while (1)
    {
        int result = scanf(" %c %lldx %100s",
                           &op, &current.pocet, current.ean);

        if (result == EOF)
            break;

        if (result != 3 || current.pocet <= 0 ||
            (op != '+' && op != '-') ||
            !CheckV(current.ean))
        {
            chyba(sum);
        }

        int index = Find(sum, len, current.ean);

        if (index != -1)
        {
            if (op == '+')
            {
                if (sum[index].pocet > LLONG_MAX - current.pocet)
                    chyba(sum);

                sum[index].pocet += current.pocet;
            }
            else
            {
                if (sum[index].pocet < current.pocet)
                {
                    printf("Nedostatecne zasoby\n");
                    continue;
                }

                sum[index].pocet -= current.pocet;
            }

            printf("> %lldx\n", sum[index].pocet);
        }
        else
        {
            if (op == '-')
            {
                printf("Nedostatecne zasoby\n");
                continue;
            }

            zboz *tmp = (zboz *)realloc(sum, (len + 1) * sizeof(zboz));

            if (tmp == NULL)
                chyba(sum);

            sum = tmp;
            sum[len++] = current;

            printf("> %lldx\n", current.pocet);
        }
    }

    free(sum);
    return 0;
}