#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct student
{
    char faculty[33];
    char name[33];
    char surname[33];
    double prumer;
} student;

void chyba(student *sum)
{
    printf("Nespravny vstup\n");
    free(sum);
    exit(1);
}

int FindD(student *sum, int len, student current)
{
    for (int i = 0; i < len; ++i)
    {
        if (strcmp(sum[i].faculty, current.faculty) == 0 &&
            strcmp(sum[i].surname, current.surname) == 0)
        {
            printf("Jsou duplicity: %s %s a %s %s\n",
                   sum[i].name, sum[i].surname,
                   current.name, current.surname);
            return 1;
        }
    }

    return 0;
}

void FindBest(student *sum, int len)
{
    double best = 6.0;
    char bestFaculty[33] = "";

    for (int i = 0; i < len; ++i)
    {
        double sumPrumer = 0;
        int count = 0;

        for (int j = 0; j < len; ++j)
        {
            if (strcmp(sum[i].faculty, sum[j].faculty) == 0)
            {
                sumPrumer += sum[j].prumer;
                count++;
            }
        }

        double average = sumPrumer / count;

        if (average < best)
        {
            best = average;
            strcpy(bestFaculty, sum[i].faculty);
        }
    }

    printf("Skola s nejlepsim prumerem: %s %.6f\n",
           bestFaculty, best);
}

int main()
{
    int len = 0;
    student *sum = NULL;

    while (1)
    {
        student current;

        int result = scanf("%32[^:]: %32s %32s, %lf",
                           current.faculty,
                           current.name,
                           current.surname,
                           &current.prumer);

        if (result == EOF)
            break;

        if (result != 4 ||
            current.prumer > 5 ||
            current.prumer < 1)
        {
            chyba(sum);
        }

        FindD(sum, len, current);

        student *tmp = (student *) realloc(
            sum, (len + 1) * sizeof(student));

        if (tmp == NULL)
            chyba(sum);

        sum = tmp;
        sum[len++] = current;
    }

    if (len > 0)
        FindBest(sum, len);

    free(sum);
    return 0;
}   