#include <iostream>
#include <fstream>
#include <string.h>

using namespace std;

char M[200][4];
char IR[4];
char R[4];
int IC = 0;
bool C = false;

void LOAD();

int main()
{
    LOAD();
    return 0;
}

void LOAD()
{
    ifstream fin("input.txt");

    char buffer[40];
    int m = 0;

    while(!fin.eof())
    {
        fin.getline(buffer,40);

        if(strncmp(buffer,"$AMJ",4) == 0)
        {
            m = 0;
        }

        else if(strncmp(buffer,"$DTA",4) == 0)
        {
            cout << "\nProgram Loaded in Memory\n";
        }

        else if(strncmp(buffer,"$END",4) == 0)
        {
            break;
        }

        else
        {
            int k = 0;

            for(int i=0; i<strlen(buffer); i++)
            {
                M[m][k] = buffer[i];
                k++;

                if(k == 4)
                {
                    k = 0;
                    m++;
                }
            }

            if(k != 0)
            {
                while(k < 4)
                {
                    M[m][k] = ' ';
                    k++;
                }

                m++;
            }
        }
    }

    // Display Memory
    cout << "\nMemory Contents:\n";

    for(int i=0; i<m; i++)
    {
        cout << i << "\t";

        for(int j=0; j<4; j++)
        {
            cout << M[i][j];
        }

        cout << endl;
    }

    fin.close();
}