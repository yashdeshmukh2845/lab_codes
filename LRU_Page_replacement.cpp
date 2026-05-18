#include<stdio.h>

int main()
{
    int pages[50], frame[10], time[10];
    int n, f, i, j, pos, faults = 0, cnt = 0;
    int flag;

    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");

    for(i=0; i<n; i++)
    {
        scanf("%d",&pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0; i<f; i++)
    {
        frame[i] = -1;
    }

    for(i=0; i<n; i++)
    {
        flag = 0;

        // Check page hit
        for(j=0; j<f; j++)
        {
            if(frame[j] == pages[i])
            {
                cnt++;
                time[j] = cnt;
                flag = 1;
                break;
            }
        }

        // Page fault
        if(flag == 0)
        {
            pos = 0;

            for(j=1; j<f; j++)
            {
                if(time[j] < time[pos])
                {
                    pos = j;
                }
            }

            cnt++;
            frame[pos] = pages[i];
            time[pos] = cnt;
            faults++;
        }

        // Print frames
        printf("\n");

        for(j=0; j<f; j++)
        {
            printf("%d\t",frame[j]);
        }
    }

    printf("\n\nTotal Page Faults = %d",faults);

    return 0;
}