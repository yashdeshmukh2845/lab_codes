#include<stdio.h>

int main()
{
    int pages[50], frame[10];
    int n, f, i, j, k = 0, flag, faults = 0;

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
                flag = 1;
                break;
            }
        }

        // Page fault
        if(flag == 0)
        {
            frame[k] = pages[i];
            k = (k + 1) % f;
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