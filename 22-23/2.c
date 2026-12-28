#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


typedef struct Student
{
    char x;
    char jmeno1[33];
    char jmeno2[33];
    char jmeno3[33];
    int pocetJmen;
    
} Student;


void chyba(Student *sum)
{
    printf("Nespravny vstup.\n");
    free(sum);
    exit(1);
}


int ChechJ(Student *sum, int len, char jmeno1, 
          char jmeno2, char jmeno3)

{
    for (int i = 0; i < len; ++i)
    {  
        if ((Ialpha)sum[i].jmeno1 == jmeno1)
        
    }
}






int main()
{
    Student *sum = NULL;
    int len = 0;
    Student current;


    if (scanf(" %c:", &current.x) != 1 
    || (current.x != 'P' && current.x != 'R'))
    {
        chyba(sum);
    }

    if (scanf("%32s %32s %32s",
    current.jmeno1, current.jmeno2,
    current.jmeno3) != 3 )
    {
        chyba(sum);
    }

    


}