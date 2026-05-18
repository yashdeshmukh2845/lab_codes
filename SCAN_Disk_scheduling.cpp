#include<stdio.h>
#include<stdlib.h>

int main()
{
    int queue[100], temp[100];
    int n, head, disk_size;
    int i, j, seek = 0;

    printf("Enter number of requests: ");
    scanf("%d",&n);

    printf("Enter request queue:\n");

    for(i=0; i<n; i++)
    {
        scanf("%d",&queue[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d",&head);

    printf("Enter disk size: ");
    scanf("%d",&disk_size);

    // Sorting
    for(i=0; i<n; i++)
    {
        for(j=i+1; j<n; j++)
        {
            if(queue[i] > queue[j])
            {
                int t = queue[i];
                queue[i] = queue[j];
                queue[j] = t;
            }
        }
    }

    int pos;

    for(i=0; i<n; i++)
    {
        if(head < queue[i])
        {
            pos = i;
            break;
        }
    }

    // Move Right
    for(i=pos; i<n; i++)
    {
        seek += abs(queue[i] - head);
        head = queue[i];
    }

    // Move to disk end
    seek += abs((disk_size-1) - head);
    head = disk_size-1;

    // Move Left
    for(i=pos-1; i>=0; i--)
    {
        seek += abs(queue[i] - head);
        head = queue[i];
    }

    printf("\nTotal Seek Time = %d",seek);

    printf("\nAverage Seek Time = %.2f",(float)seek/n);

    return 0;
}