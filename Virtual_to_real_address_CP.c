#include <iostream>

using namespace std;

// Page Table
int pageTable[3] = {11, 23, 5};

// Page Size
int pageSize = 10;

// Address Mapping Function
int addressMap(int VA)
{
    // Find page number
    int page = VA / pageSize;

    // Find offset
    int offset = VA % pageSize;

    // Find frame number
    int frame = pageTable[page];

    // Calculate real address
    int RA = frame * pageSize + offset;

    return RA;
}

int main()
{
    int VA = 12;

    int RA = addressMap(VA);

    cout << "Virtual Address : " << VA << endl;

    cout << "Real Address : " << RA << endl;

    return 0;
}