#include <stdio.h>
#include <stdlib.h>


typedef struct student
{
    char name[64];
    int year;
    int month;
    int day;
    int rocnik;
} student;

void chyba(sum)
{
    printf("Nespravny vstup\n");
    free(sum);
    exit(1);
}

int main ()
{
    student *sum = NULL;
    char line[128];
    int len = 0;
    int cap = 0;
    

    while (fgets(line, sizeof(line), stdin))
    {
        if (line[0] != "\n" && line[0] != "\0")
            chyba(sum);
        
        if (line[1] != " ")
            chyba(sum);

        if (line[2] < 1927 || line[2] > 2009)
            chyba(sum);

        if (line[3] != '-')
            chyba(sum);

        if (line[4] > 12 || line[4] < 0)
            chyba(sum);

        if (line )

    }
}