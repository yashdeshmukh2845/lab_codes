#include <iostream>
using namespace std;

int main()
{
    int p, r, i, j, k;

    cout << "Enter number of processes: ";
    cin >> p;

    cout << "Enter number of resources: ";
    cin >> r;

    int alloc[10][10], request[10][10];
    int available[10];

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for(i = 0; i < p; i++)
    {
        for(j = 0; j < r; j++)
        {
            cin >> alloc[i][j];
        }
    }

    // Input Request Matrix
    cout << "\nEnter Request Matrix:\n";

    for(i = 0; i < p; i++)
    {
        for(j = 0; j < r; j++)
        {
            cin >> request[i][j];
        }
    }

    // Input Available Resources
    cout << "\nEnter Available Resources:\n";

    for(i = 0; i < r; i++)
    {
        cin >> available[i];
    }

    int finish[10] = {0};
    int deadlock = 0;

    // Deadlock Detection Algorithm
    for(k = 0; k < p; k++)
    {
        for(i = 0; i < p; i++)
        {
            if(finish[i] == 0)
            {
                int flag = 1;

                for(j = 0; j < r; j++)
                {
                    if(request[i][j] > available[j])
                    {
                        flag = 0;
                        break;
                    }
                }

                if(flag == 1)
                {
                    for(j = 0; j < r; j++)
                    {
                        available[j] += alloc[i][j];
                    }

                    finish[i] = 1;

                    cout << "\nP" << i << " is completed";
                }
            }
        }
    }

    // Check Deadlock
    for(i = 0; i < p; i++)
    {
        if(finish[i] == 0)
        {
            deadlock = 1;

            cout << "\nProcess P" << i << " is in Deadlock";
        }
    }

    if(deadlock == 0)
    {
        cout << "\nNo Deadlock Detected";
    }

    return 0;
}