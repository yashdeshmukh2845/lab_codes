#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Main Memory
char M[400][4];

char IR[4];
char R[4];

int IC;
int SI;
int PI;

int PTR;

bool frameUsed[40];

fstream infile;
fstream outfile;

// ================= INIT =================
void INIT()
{
    for(int i=0;i<400;i++)
    {
        for(int j=0;j<4;j++)
        {
            M[i][j]=' ';
        }
    }

    for(int i=0;i<4;i++)
    {
        IR[i]=' ';
        R[i]=' ';
    }

    IC=0;
    SI=0;
    PI=0;

    PTR=0;

    for(int i=0;i<40;i++)
    {
        frameUsed[i]=false;
    }
}

// ================= ALLOCATE FRAME =================
int allocateFrame()
{
    for(int i=0;i<40;i++)
    {
        if(frameUsed[i]==false)
        {
            frameUsed[i]=true;

            return i;
        }
    }

    return -1;
}

// ================= ADDRESS MAP =================
int addressMap(int VA)
{
    int page = VA / 10;

    int offset = VA % 10;

    // Page Fault
    if(M[PTR + page][0] == ' ')
    {
        PI = 3;
        return -1;
    }

    int frame =
        (M[PTR + page][2]-'0')*10 +
        (M[PTR + page][3]-'0');

    return frame*10 + offset;
}

// ================= VALID PAGE FAULT =================
void validPageFault()
{
    int page =
        ((IR[2]-'0')*10 + (IR[3]-'0')) / 10;

    int frame = allocateFrame();

    // Update Page Table
    M[PTR + page][0]='1';

    M[PTR + page][2]=(frame/10)+'0';

    M[PTR + page][3]=(frame%10)+'0';

    cout << "Valid Page Fault Handled\n";
}

// ================= GD =================
void GD()
{
    string line;

    getline(infile,line);

    int loc =
        (IR[2]-'0')*10 +
        (IR[3]-'0');

    int RA = addressMap(loc);

    int k=0;

    for(int i=0;i<10;i++)
    {
        for(int j=0;j<4;j++)
        {
            if(k < line.length())
            {
                M[RA+i][j]=line[k++];
            }
            else
            {
                M[RA+i][j]=' ';
            }
        }
    }
}

// ================= PD =================
void PD()
{
    int loc =
        (IR[2]-'0')*10 +
        (IR[3]-'0');

    int RA = addressMap(loc);

    for(int i=0;i<10;i++)
    {
        for(int j=0;j<4;j++)
        {
            outfile << M[RA+i][j];
        }
    }

    outfile << endl;
}

// ================= H =================
void H()
{
    outfile << "\nPROGRAM TERMINATED\n";
}

// ================= MOS =================
void MOS()
{
    // Valid Page Fault
    if(PI==3)
    {
        // Only GD and SR can cause valid PF
        if(
            (IR[0]=='G' && IR[1]=='D') ||
            (IR[0]=='S' && IR[1]=='R')
        )
        {
            validPageFault();

            PI=0;

            IC--;

            return;
        }
        else
        {
            outfile << "INVALID PAGE FAULT\n";
            return;
        }
    }

    if(SI==1)
    {
        GD();
    }

    else if(SI==2)
    {
        PD();
    }

    else if(SI==3)
    {
        H();
    }

    SI=0;
}

// ================= EXECUTE =================
void EXECUTE_USER_PROGRAM()
{
    while(true)
    {
        int RA = addressMap(IC);

        // Handle Page Fault
        if(PI==3)
        {
            MOS();
            continue;
        }

        // FETCH
        for(int i=0;i<4;i++)
        {
            IR[i]=M[RA][i];
        }

        IC++;

        // GD
        if(IR[0]=='G' && IR[1]=='D')
        {
            int operand =
                (IR[2]-'0')*10 +
                (IR[3]-'0');

            int map = addressMap(operand);

            // Valid PF
            if(PI==3)
            {
                MOS();
                IC--;
                continue;
            }

            SI=1;
            MOS();
        }

        // PD
        else if(IR[0]=='P' && IR[1]=='D')
        {
            SI=2;
            MOS();
        }

        // H
        else if(IR[0]=='H')
        {
            SI=3;
            MOS();
            break;
        }
    }
}

// ================= START =================
void START_EXECUTION()
{
    IC=0;

    EXECUTE_USER_PROGRAM();
}

// ================= LOAD =================
void LOAD()
{
    infile.open("input.txt",ios::in);

    outfile.open("output.txt",ios::out);

    string line;

    int page=0;

    while(getline(infile,line))
    {
        // $AMJ
        if(line.substr(0,4)=="$AMJ")
        {
            INIT();

            int ptFrame = allocateFrame();

            PTR = ptFrame * 10;
        }

        // $DTA
        else if(line.substr(0,4)=="$DTA")
        {
            START_EXECUTION();
        }

        // $END
        else if(line.substr(0,4)=="$END")
        {
            continue;
        }

        // Program Cards
        else
        {
            int frame = allocateFrame();

            int frameAddress = frame * 10;

            // Page Table Entry
            M[PTR + page][0]='1';

            M[PTR + page][2]=(frame/10)+'0';

            M[PTR + page][3]=(frame%10)+'0';

            page++;

            int k=0;

            for(int i=0;i<10;i++)
            {
                for(int j=0;j<4;j++)
                {
                    if(k < line.length())
                    {
                        M[frameAddress+i][j]=line[k++];
                    }
                    else
                    {
                        M[frameAddress+i][j]=' ';
                    }
                }
            }
        }
    }

    infile.close();
    outfile.close();
}

int main()
{
    LOAD();

    cout << "Execution Completed\n";

    return 0;
}