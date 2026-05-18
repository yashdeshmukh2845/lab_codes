#include<stdio.h>
#include<stdlib.h>

int main()
{
    int queue[100], visited[100];
    int n, head, i, j;
    int seek = 0;

    printf("Enter number of requests: ");
    scanf("%d",&n);

    printf("Enter request queue:\n");

    for(i=0; i<n; i++)
    {
        scanf("%d",&queue[i]);
        visited[i] = 0;
    }

    printf("Enter initial head position: ");
    scanf("%d",&head);

    for(i=0; i<n; i++)
    {
        int min = 9999;
        int pos = -1;

        for(j=0; j<n; j++)
        {
            if(visited[j] == 0)
            {
                int dist = abs(queue[j] - head);

                if(dist < min)
                {
                    min = dist;
                    pos = j;
                }
            }
        }

        seek += min;
        head = queue[pos];
        visited[pos] = 1;
    }

    printf("\nTotal Seek Time = %d",seek);

    printf("\nAverage Seek Time = %.2f",(float)seek/n);

    return 0;
}