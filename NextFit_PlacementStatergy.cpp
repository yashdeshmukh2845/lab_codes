#include<stdio.h>

int main()
{
    int block[20], process[20];
    int b, p, i, j, pos = 0;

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
        int allocated = 0;

        for(j=0; j<b; j++)
        {
            int index = (pos + j) % b;

            if(block[index] >= process[i])
            {
                printf("%d\t\t%d\t\t%d\n",
                       i+1, process[i], index+1);

                block[index] -= process[i];

                pos = index;

                allocated = 1;
                break;
            }
        }

        if(allocated == 0)
        {
            printf("%d\t\t%d\t\tNot Allocated\n",
                   i+1, process[i]);
        }
    }

    return 0;
}