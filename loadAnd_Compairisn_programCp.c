#include <stdio.h>
#include <string.h>

char M[200][4];
char buffer[40];

int main()
{
    FILE *fp;

    fp = fopen("input.txt", "r");

    int m = 0;

    while(fgets(buffer, 40, fp))
    {
        if(buffer[0] == '$' && buffer[1] == 'D')
            continue;

        if(buffer[0] == '$' && buffer[1] == 'E')
            break;

        int k = 0;

        while(k < strlen(buffer))
        {
            for(int j = 0; j < 4; j++)
            {
                M[m][j] = buffer[k];
                k++;
            }

            m++;
        }
    }

    fclose(fp);

    printf("Program Loaded in Memory\n");

    for(int i = 0; i < m; i++)
    {
        printf("%d\t", i);

        for(int j = 0; j < 4; j++)
        {
            printf("%c", M[i][j]);
        }

        printf("\n");
    }

    return 0;
}