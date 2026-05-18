#include <stdio.h>
#include <string.h>

char M[400][5];
char buffer[40];

int main()
{
    FILE *fp;

    fp = fopen("input.txt", "r");

    if(fp == NULL)
    {
        printf("File not found\n");
        return 0;
    }

    int page = 0;
    int offset = 0;

    while(fgets(buffer, 40, fp))
    {
        // Ignore control cards
        if(buffer[0] == '$')
            continue;

        // Remove newline
        buffer[strcspn(buffer, "\n")] = '\0';

        int k = 0;

        while(k < strlen(buffer))
        {
            char word[5];

            for(int j = 0; j < 4 && k < strlen(buffer); j++)
            {
                word[j] = buffer[k];
                k++;
            }

            word[4] = '\0';

            // Calculate memory location using paging
            int loc = page * 10 + offset;

            strcpy(M[loc], word);

            offset++;

            // If page full
            if(offset == 10)
            {
                page++;
                offset = 0;
            }
        }
    }

    fclose(fp);

    printf("Program Loaded Using Paging\n\n");

    // Display memory
    for(int i = 0; i < 30; i++)
    {
        if(strlen(M[i]) > 0)
        {
            printf("%d\t%s\n", i, M[i]);
        }
    }

    return 0;
}