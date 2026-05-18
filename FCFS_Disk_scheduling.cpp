#include<stdio.h>
#include<stdlib.h>

int main()
{
    int n, head, i;
    int queue[100];
    int seek = 0;

    printf("Enter number of requests: ");
    scanf("%d",&n);

    printf("Enter disk queue:\n");

    for(i=0; i<n; i++)
    {
        scanf("%d",&queue[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d",&head);

    for(i=0; i<n; i++)
    {
        seek = seek + abs(queue[i] - head);

        head = queue[i];
    }

    printf("\nTotal Seek Time = %d",seek);

    printf("\nAverage Seek Time = %.2f",(float)seek/n);

    return 0;
}