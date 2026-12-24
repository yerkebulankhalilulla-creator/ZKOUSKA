#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int CheckI(Dom *sum, int len, char x) // to check whether that letter exists
{  
    for (int i = 0; i < len; ++i)
    {
        if (sum[i].x == x)
        {
            return 0;
        }
    }
    
    return 1;
}




int main()
{      
    Dom *sum = NULL;
    char x;
    int len = 0;
    Dom current;

    if (scanf(" %c", current.x) != 1)
    {
        chyba(sum);
    }

    {   
        
        if (scanf("[%d,%d,%d,%d]",
        &current.a, &current.b,
        &current.c, &current.d) != 4
        || current.a < 0 || current.a > 6
        || current.b < 0 || current.b > 6
        || current.c < 0 || current.c > 6
        || current.d < 0 || current.d > 6)
        {
            chyba(sum);
        }

        if (CheckI(sum, len, x) == 0)
        {
            chyba(sum);
        }

        Dom *tmp = (Dom *)realloc(sum, (len + 1) * sizeof(Dom));
        if (tmp == NULL)
        {
            chyba(sum);
        }

        sum = tmp;
        sum[len++] = current;
    }

    








    free(sum);
    return 0;
}
    