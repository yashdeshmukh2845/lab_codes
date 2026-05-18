#include <iostream>
using namespace std;

int main()
{
    int p, r;

    cout << "Enter number of processes: ";
    cin >> p;

    cout << "Enter number of resources: ";
    cin >> r;

    int alloc[10][10], maxm[10][10], need[10][10];
    int total[10], available[10];
    int finish[10] = {0}, safe[10];

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < p; i++)
    {
        for(int j = 0; j < r; j++)
        {
            cin >> alloc[i][j];
        }
    }

    // Input Max Matrix
    cout << "\nEnter Max Matrix:\n";
    for(int i = 0; i < p; i++)
    {
        for(int j = 0; j < r; j++)
        {
            cin >> maxm[i][j];
        }
    }

    // Input Total Resources
    cout << "\nEnter Total Resources:\n";
    for(int i = 0; i < r; i++)
    {
        cin >> total[i];
    }

    // Calculate Need Matrix
    for(int i = 0; i < p; i++)
    {
        for(int j = 0; j < r; j++)
        {
            need[i][j] = maxm[i][j] - alloc[i][j];
        }
    }

    // Calculate Available Resources
    for(int i = 0; i < r; i++)
    {
        int sum = 0;

        for(int j = 0; j < p; j++)
        {
            sum += alloc[j][i];
        }

        available[i] = total[i] - sum;
    }

    int count = 0;

    while(count < p)
    {
        bool found = false;

        for(int i = 0; i < p; i++)
        {
            if(finish[i] == 0)
            {
                int j;

                for(j = 0; j < r; j++)
                {
                    if(need[i][j] > available[j])
                        break;
                }

                // Process can execute
                if(j == r)
                {
                    cout << "\nP" << i << " is executed";

                    cout << "\nAvailable Before: ";
                    for(int k = 0; k < r; k++)
                    {
                        cout << available[k] << " ";
                    }

                    // Release resources
                    for(int k = 0; k < r; k++)
                    {
                        available[k] += alloc[i][k];
                    }

                    cout << "\nAvailable After : ";
                    for(int k = 0; k < r; k++)
                    {
                        cout << available[k] << " ";
                    }

                    finish[i] = 1;
                    safe[count] = i;
                    count++;
                    found = true;

                    cout << endl;
                }
            }
        }

        if(found == false)
        {
            cout << "\nSystem is NOT in safe state";
            return 0;
        }
    }

    // Print Need Matrix
    cout << "\nNeed Matrix:\n";

    for(int i = 0; i < p; i++)
    {
        for(int j = 0; j < r; j++)
        {
            cout << need[i][j] << " ";
        }

        cout << endl;
    }

    // Print Safe Sequence
    cout << "\nSystem is in SAFE state\n";
    cout << "Safe Sequence: ";

    for(int i = 0; i < p; i++)
    {
        cout << "P" << safe[i] << " ";
    }

    return 0;
}