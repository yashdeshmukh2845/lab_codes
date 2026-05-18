#include <iostream>
using namespace std;

int main()
{
    int pageTable[20];
    int pages, pageSize;
    int logicalAddress;

    cout << "Enter number of pages: ";
    cin >> pages;

    cout << "Enter page size: ";
    cin >> pageSize;

    // Input page table
    cout << "Enter frame number for each page:\n";

    for(int i = 0; i < pages; i++)
    {
        cout << "Page " << i << ": ";
        cin >> pageTable[i];
    }

    // Input logical address
    cout << "Enter logical address: ";
    cin >> logicalAddress;

    // Calculate page number and offset
    int pageNo = logicalAddress / pageSize;
    int offset = logicalAddress % pageSize;

    // Check valid page
    if(pageNo >= pages)
    {
        cout << "Invalid Page Number";
        return 0;
    }

    // Find frame number
    int frameNo = pageTable[pageNo];

    // Physical address calculation
    int physicalAddress = (frameNo * pageSize) + offset;

    cout << "\nPage Number  : " << pageNo;
    cout << "\nOffset       : " << offset;
    cout << "\nFrame Number : " << frameNo;
    cout << "\nPhysical Address = " << physicalAddress;

    return 0;
}