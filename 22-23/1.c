#include <stdio.h>
#include <stdlib.h>

typedef struct Dom
{
    char x;
    int a, b, c, d;
} Dom;

void chyba(Dom *sum)
{
    printf("Nespravny vstup\n");
    free(sum);
    exit(1);
}

int CheckI(Dom *sum, int len, char x)
{
    for (int i = 0; i < len; ++i)
    {
        if (sum[i].x == x)
            return 0;
    }

    return 1;
}

int SameDom(Dom x, Dom y)
{
    int a[4] = {x.a, x.b, x.c, x.d};
    int b[4] = {y.a, y.b, y.c, y.d};

    for (int i = 0; i < 4; ++i)
    {
        int same = 1;

        for (int j = 0; j < 4; ++j)
        {
            if (a[(i + j) % 4] != b[j])
            {
                same = 0;
                break;
            }
        }

        if (same)
            return 1;
    }

    return 0;
}

int main()
{
    Dom *sum = NULL;
    int len = 0;
    Dom current;

    while (scanf(" %c", &current.x) == 1)
    {
        if (scanf("[%d,%d,%d,%d]",
            &current.a, &current.b,
            &current.c, &current.d) != 4
            || current.a < 0 || current.a > 6
            || current.b < 0 || current.b > 6
            || current.c < 0 || current.c > 6
            || current.d < 0 || current.d > 6
            || !CheckI(sum, len, current.x))
        {
            chyba(sum);
        }

        Dom *tmp = (Dom *)realloc(sum, (len + 1) * sizeof(Dom));

        if (tmp == NULL)
            chyba(sum);

        sum = tmp;
        sum[len++] = current;
    }

    int *visited = (int *) calloc(len, sizeof(int));

    if (visited == NULL && len > 0)
        chyba(sum);

    int unikatni = 0;

    for (int i = 0; i < len; ++i)
    {
        if (visited[i])
            continue;

        unikatni++;

        int count = 1;

        for (int j = i + 1; j < len; ++j)
        {
            if (!visited[j] && SameDom(sum[i], sum[j]))
            {
                visited[j] = 1;
                count++;
            }
        }

        if (count > 1)
        {
            int first = 1;

            for (int j = i; j < len; ++j)
            {
                if (j == i || (visited[j] && SameDom(sum[i], sum[j])))
                {
                    if (!first)
                        printf(" = ");

                    printf("%c", sum[j].x);
                    first = 0;
                }
            }

            printf("\n");
        }
    }

    printf("Unikatni: %d\n", unikatni);
    printf("Duplikaty:\n");

    free(visited);
    free(sum);

    return 0;
}