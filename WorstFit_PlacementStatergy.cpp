#include<stdio.h>

int main()
{
    int block[20], process[20];
    int b, p, i, j;

    printf("Enter number of memory blocks: ");
    scanf("%d",&b);

    printf("Enter block sizes:\n");

    for(i=0; i<b; i++)
    {
        scanf("%d",&block[i]);
    }

    printf("Enter number of processes: ");
    scanf("%d",&p);

    printf("Enter process sizes:\n");

    for(i=0; i<p; i++)
    {
        scanf("%d",&process[i]);
    }

    printf("\nProcess No\tProcess Size\tBlock No\n");

    for(i=0; i<p; i++)
    {
        int worst = -1;

        for(j=0; j<b; j++)
        {
            if(block[j] >= process[i])
            {
                if(worst == -1 || block[j] > block[worst])
                {
                    worst = j;
                }
            }
        }

        if(worst != -1)
        {
            printf("%d\t\t%d\t\t%d\n",
                   i+1, process[i], worst+1);

            block[worst] -= process[i];
        }
        else
        {
            printf("%d\t\t%d\t\tNot Allocated\n",
                   i+1, process[i]);
        }
    }

    return 0;
}