#include <iostream>
#include <fstream>
#include <string>

using namespace std;

char M[100][4];
char IR[4];
char R[4];

int IC;
int SI;
int PI;
int TI;

bool C;

fstream infile;
fstream outfile;

// Initialize
void INIT() {

    for(int i = 0; i < 100; i++) {
        for(int j = 0; j < 4; j++) {
            M[i][j] = ' ';
        }
    }

    for(int i = 0; i < 4; i++) {
        IR[i] = ' ';
        R[i] = ' ';
    }

    IC = 0;
    SI = 0;
    PI = 0;
    TI = 0;
    C = false;
}

// READ
void READ() {

    string line;

    getline(infile, line);

    if(line.substr(0,4) == "$END") {

        outfile << "ERROR: Out of Data\n";
        return;
    }

    int loc = (IR[2]-'0')*10 + (IR[3]-'0');

    int k = 0;

    for(int i = 0; i < 10; i++) {

        for(int j = 0; j < 4; j++) {

            if(k < line.length()) {
                M[loc+i][j] = line[k++];
            }
            else {
                M[loc+i][j] = ' ';
            }
        }
    }
}

// WRITE
void WRITE() {

    int loc = (IR[2]-'0')*10 + (IR[3]-'0');

    for(int i = 0; i < 10; i++) {

        for(int j = 0; j < 4; j++) {

            outfile << M[loc+i][j];
        }
    }

    outfile << endl;
}

// TERMINATE
void TERMINATE() {

    outfile << "\nProgram Terminated\n";
}

// MOS
void MOS() {

    // Service Interrupts
    if(SI == 1) {

        READ();
    }

    else if(SI == 2) {

        WRITE();
    }

    else if(SI == 3) {

        TERMINATE();
    }

    // Program Interrupts
    if(PI == 1) {

        outfile << "ERROR: Operation Code Error\n";
    }

    else if(PI == 2) {

        outfile << "ERROR: Operand Error\n";
    }

    else if(PI == 3) {

        outfile << "ERROR: Invalid Page Fault\n";
    }

    // Time Interrupt
    if(TI == 2) {

        outfile << "ERROR: Time Limit Exceeded\n";
    }

    SI = 0;
    PI = 0;
}

// Execute Program
void EXECUTE_USER_PROGRAM() {

    while(true) {

        // Fetch
        for(int i = 0; i < 4; i++) {

            IR[i] = M[IC][i];
        }

        IC++;

        // Validate instruction
        bool valid = false;

        if(
            (IR[0]=='G' && IR[1]=='D') ||
            (IR[0]=='P' && IR[1]=='D') ||
            (IR[0]=='L' && IR[1]=='R') ||
            (IR[0]=='S' && IR[1]=='R') ||
            (IR[0]=='C' && IR[1]=='R') ||
            (IR[0]=='B' && IR[1]=='T') ||
            (IR[0]=='H')
        ) {
            valid = true;
        }

        // Opcode Error
        if(!valid) {

            PI = 1;
            MOS();
            break;
        }

        // Operand Error
        if(IR[0] != 'H') {

            if(IR[2]<'0' || IR[2]>'9' ||
               IR[3]<'0' || IR[3]>'9') {

                PI = 2;
                MOS();
                break;
            }
        }

        // GD
        if(IR[0]=='G' && IR[1]=='D') {

            SI = 1;
            MOS();
        }

        // PD
        else if(IR[0]=='P' && IR[1]=='D') {

            SI = 2;
            MOS();
        }

        // H
        else if(IR[0]=='H') {

            SI = 3;
            MOS();
            break;
        }
    }
}

// START
void START_EXECUTION() {

    IC = 0;

    EXECUTE_USER_PROGRAM();
}

// LOAD
void LOAD() {

    infile.open("input.txt", ios::in);
    outfile.open("output.txt", ios::out);

    string line;

    int m = 0;

    while(getline(infile, line)) {

        if(line.substr(0,4) == "$AMJ") {

            INIT();
        }

        else if(line.substr(0,4) == "$DTA") {

            START_EXECUTION();
        }

        else if(line.substr(0,4) == "$END") {

            continue;
        }

        else {

            int k = 0;

            for(int i = 0; i < line.length()/4; i++) {

                for(int j = 0; j < 4; j++) {

                    M[m][j] = line[k++];
                }

                m++;
            }
        }
    }

    infile.close();
    outfile.close();
}

int main() {

    LOAD();

    cout << "Execution Completed\n";

    return 0;
}