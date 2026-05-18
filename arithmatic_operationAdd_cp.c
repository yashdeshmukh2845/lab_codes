#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char M[200][5];
char IR[5];
char R[5];

int IC;

void executeUserProgram()
{
    while(1)
    {
        // Fetch instruction
        strcpy(IR, M[IC]);

        IC++;

        // GD
        if(IR[0]=='G' && IR[1]=='D')
        {
            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            printf("Enter data: ");
            scanf("%s", M[loc]);
        }

        // PD
        else if(IR[0]=='P' && IR[1]=='D')
        {
            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            printf("Output: %s\n", M[loc]);
        }

        // LR
        else if(IR[0]=='L' && IR[1]=='R')
        {
            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            strcpy(R, M[loc]);
        }

        // SR
        else if(IR[0]=='S' && IR[1]=='R')
        {
            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            strcpy(M[loc], R);
        }

        // AD
        else if(IR[0]=='A' && IR[1]=='D')
        {
            int loc = (IR[2]-'0')*10 + (IR[3]-'0');

            int a = atoi(R);

            int b = atoi(M[loc]);

            int sum = a + b;

            sprintf(R, "%d", sum);
        }

        // H
        else if(IR[0]=='H')
        {
            break;
        }
    }
}

int main()
{
    // Program loaded in memory
    strcpy(M[0], "GD10");
    strcpy(M[1], "GD20");
    strcpy(M[2], "LR10");
    strcpy(M[3], "AD20");
    strcpy(M[4], "SR30");
    strcpy(M[5], "PD30");
    strcpy(M[6], "H");

    IC = 0;

    executeUserProgram();

    return 0;
}