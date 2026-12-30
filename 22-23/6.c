#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct student
{
    char name[65];
    int year;
    int month;
    int day;
    int rocnik;
} student;

void chyba(student *sum)
{
    printf("Nespravny vstup\n");
    free(sum);
    exit(1);
}

int LeapYear(int year)
{
    if ((year % 400 == 0) || 
        ((year % 4 == 0) && (year % 100 != 0)))
    {
        return 1;
    }

    return 0;
}

int CheckD(int year, int month, int day)
{
    int res = LeapYear(year);
    int maxDay;

    if (month < 1 || month > 12)
        return 0;

    if (month == 2)
        maxDay = res ? 29 : 28;
    else if (month == 4 || month == 6 ||
             month == 9 || month == 11)
        maxDay = 30;
    else
        maxDay = 31;

    if (day < 1 || day > maxDay)
        return 0;

    return 1;
}

int CheckR(int rocnik)
{
    if (rocnik > 6 || rocnik < 1)
    {
        return 0;
    }

    return 1;
}

int CheckN(char *name)
{
    if (name[0] == '\0')
        return 0;

    for (int i = 0; name[i] != '\0'; ++i)
    {
        if (!isalpha((unsigned char)name[i]))
            return 0;
    }

    return 1;
}



int SortR(student *sum, int len)
{
    
    for (int i = 0; i < len; ++i)
    {
        for (int j = 0; j < len - 1 - i; ++j)
        {
            if (sum[j].rocnik > sum[j + 1].rocnik)
            {
                student tmp = sum[j];
                sum[j] = sum[j + 1];
                sum[j + 1] = tmp;
            }
        }
    }

    return 1;
}

void Print(student *sum, int len)
{   
    printf("[");
    int count = 0;

    for (int i = 0; i < len; ++i)
    {
        if (count > 0)
            printf(", ");

        printf("%s %04d-%02d-%02d %d",
            sum[i].name,
            sum[i].year,
            sum[i].month,
            sum[i].day,
            sum[i].rocnik);

        count++;
    } printf("]\n");
} 


int main ()
{
    student *sum = NULL;
    char line[128];
    int len = 0;
    int cap = 0;
    student current;

    while (fgets(line, sizeof(line), stdin))
    {
        if (sscanf(line, "%64s %d-%d-%d %d",
               current.name,
               &current.year,
               &current.month,
               &current.day,
               &current.rocnik) != 5 ||
            CheckD(current.year, current.month,
            current.day) == 0 || 
            CheckN(current.name) == 0 ||
            CheckR(current.rocnik) == 0)
        {   
             chyba(sum);
        }


        if (len == cap)
        {
            cap = cap == 0 ? 1 : cap * 2;
            
            student *tmp = (student *) realloc(sum, cap * sizeof(student));
            if (tmp == NULL)
            {
                chyba(sum);
            }
            sum = tmp;
        }
        sum[len++] = current;
    }

    SortR(sum, len);
    Print(sum, len);


    free(sum);
    return 0;
}