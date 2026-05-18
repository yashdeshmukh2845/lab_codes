#include <iostream>
#include <fstream>
#include <string>

using namespace std;

char M[100][4];
char IR[4];

int IC;
int SI;
int PI;
int TI;

int TTC; // Total Time Counter
int LLC; // Line Limit Counter

int TTL; // Total Time Limit
int TLL; // Total Line Limit

fstream infile;
fstream outfile;

// ================= INIT =================
void INIT()
{
    for(int i=0;i<100;i++)
    {
        for(int j=0;j<4;j++)
        {
            M[i][j]=' ';
        }
    }

    for(int i=0;i<4;i++)
    {
        IR[i]=' ';
    }

    IC=0;
    SI=0;
    PI=0;
    TI=0;

    TTC=0;
    LLC=0;
}

// ================= READ =================
void READ()
{
    string line;

    getline(infile,line);

    int loc =
        (IR[2]-'0')*10 +
        (IR[3]-'0');

    int k=0;

    for(int i=0;i<10;i++)
    {
        for(int j=0;j<4;j++)
        {
            if(k < line.length())
            {
                M[loc+i][j]=line[k++];
            }
            else
            {
                M[loc+i][j]=' ';
            }
        }
    }
}

// ================= WRITE =================
void WRITE()
{
    LLC++;

    // Line Limit Exceeded
    if(LLC > TLL)
    {
        outfile << "ERROR : LINE LIMIT EXCEEDED\n";
        return;
    }

    int loc =
        (IR[2]-'0')*10 +
        (IR[3]-'0');

    for(int i=0;i<10;i++)
    {
        for(int j=0;j<4;j++)
        {
            outfile << M[loc+i][j];
        }
    }

    outfile << endl;
}

// ================= TERMINATE =================
void TERMINATE()
{
    outfile << "\nPROGRAM TERMINATED\n";
}

// ================= MOS =================
void MOS()
{
    // Time Limit Exceeded
    if(TI==2)
    {
        outfile << "ERROR : TIME LIMIT EXCEEDED\n";
        return;
    }

    if(SI==1)
    {
        READ();
    }

    else if(SI==2)
    {
        WRITE();
    }

    else if(SI==3)
    {
        TERMINATE();
    }

    SI=0;
}

// ================= EXECUTE =================
void EXECUTE_USER_PROGRAM()
{
    while(true)
    {
        // FETCH
        for(int i=0;i<4;i++)
        {
            IR[i]=M[IC][i];
        }

        IC++;

        // Increment TTC
        TTC++;

        // Time Limit Exceeded
        if(TTC > TTL)
        {
            TI=2;
            MOS();
            break;
        }

        // GD
        if(IR[0]=='G' && IR[1]=='D')
        {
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

    int m=0;

    while(getline(infile,line))
    {
        // $AMJ
        if(line.substr(0,4)=="$AMJ")
        {
            INIT();

            // Read TTL and TLL
            TTL = stoi(line.substr(8,4));

            TLL = stoi(line.substr(12,4));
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
            int k=0;

            for(int i=0;i<line.length()/4;i++)
            {
                for(int j=0;j<4;j++)
                {
                    M[m][j]=line[k++];
                }

                m++;
            }
        }
    }

    infile.close();
    outfile.close();
}

// ================= MAIN =================
int main()
{
    LOAD();

    cout << "Execution Completed\n";

    return 0;
}