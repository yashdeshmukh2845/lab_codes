#include <iostream>
using namespace std;

int main()
{
    int mem, process, i;

    cout << "Enter total memory size: ";
    cin >> mem;

    cout << "Enter number of processes: ";
    cin >> process;

    int p[20];

    cout << "Enter process sizes:\n";

    for(i = 0; i < process; i++)
    {
        cin >> p[i];
    }

    cout << "\nProcess No\tProcess Size\tAllocated Block\n";

    for(i = 0; i < process; i++)
    {
        int block = 1;

        // Find nearest power of 2
        while(block < p[i])
        {
            block = block * 2;
        }

        // Check memory availability
        if(block <= mem)
        {
            cout << i+1 << "\t\t"
                 << p[i] << "\t\t"
                 << block << endl;

            mem = mem - block;
        }
        else
        {
            cout << i+1 << "\t\t"
                 << p[i] << "\t\t"
                 << "Not Allocated" << endl;
        }
    }

    cout << "\nRemaining Memory = " << mem;

    return 0;
}