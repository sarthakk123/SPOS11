/*
Practical 1: Design suitable Data structures and implement Pass I and Pass-II of a two-pass assembler for pseudo-machine. Implementation should consist of a few instructions from each category and few assembler directives. The output of Pass-I (intermediate code file and symbol table) should be input for Pass-II.
*/

#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

int main()
{
    const char *code[9][4] = {
        {"PRG1", "START", "", ""},
        {"", "USING", "1", "15"},
        {"", "L", "R1,A", ""},
        {"", "A", "R1,B", ""},
        {"", "ST", "R1,C", ""},
        {"FOUR", "DC", "F'4'", ""},
        {"FIVE", "DC", "1F'5'", ""},
        {"TEMP", "DS", "1F", ""},
        {"", "END", "", ""}};

    char av[8], avail[16] = {'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N', 'N'};
    int i, j, k, count[3], lc[9] = {0, 4, 8, 12, 16, 20, 24, 28, 32}, loc = 0;

    cout << "--------------------------------------------------------" << endl;
    cout << "LABEL\t\tOPCODE\t\tOP1\t\tOP2" << endl;
    cout << "--------------------------------------------------------" << endl;

    for (int i = 0; i <= 8; i++)
    {
        for (int j = 0; j <= 3; j++)
        {
            cout << code[i][j] << "\t\t";
        }
        cout << endl;
    }

    // ----------------------------------------------------------------------------------
    // --- PASS-I Simulation: Calculating LC Values and Symbol Table ---

    cin.get();
    cout << "\n--------------------------------------------------------" << endl;
    cout << "VALUES FOR LC (Pass I Simulation):" << endl
         << endl;

    for (int j = 0; j <= 8; j++)
    {
        if ((strcmp(code[j][1], "START") != 0) &&
            (strcmp(code[j][1], "USING") != 0) &&
            (strcmp(code[j][1], "L") != 0))
        {
            cout << "LC[" << j << "]: " << lc[j] << "\t";
        }
    }
    cout << endl;

    // ----------------------------------------------------------------------------------
    // --- SYMBOL TABLE Generation ---

    cout << endl
         << endl
         << "SYMBOL TABLE:" << endl;
    cout << "--------------------------------------------------------" << endl;
    cout << "SYMBOL\t\tVALUE\t\tLENGTH\t\tR/A" << endl;
    cout << endl;

    loc = 0;
    for (int i = 0; i < 9; i++)
    {
        // 1. START: Initializes LOC and adds label to SYMTAB
        if (strcmp(code[i][1], "START") == 0)
        {
            if (strcmp(code[i][0], "") != 0)
            {
                cout << code[i][0] << "\t\t" << loc << "\t\t" << "4" << "\t\t" << "R" << endl;
            }
        }
        // 2. Line with a LABEL: Add label to SYMTAB and increment LOC
        else if (strcmp(code[i][0], "") != 0)
        {
            cout << code[i][0] << "\t\t" << loc << "\t\t" << "4" << "\t\t" << "R" << endl;
            loc = loc + 4;
        }
        // 3. USING: Directive, no SYMTAB entry, no LOC change in typical setup
        else if (strcmp(code[i][1], "USING") == 0)
        {
            // No action needed for SYMTAB/LOC
        }
        // 4. All other instructions/directives without a label (e.g., L, A, ST, END)
        else
        {
            loc = loc + 4;
        }
    }

    // ----------------------------------------------------------------------------------
    // --- BASE TABLE / Register Availability Simulation ---

    cout << endl
         << endl
         << endl
         << "BASE TABLE / REGISTER AVAILABILITY:" << endl;
    cout << "--------------------------------------------------------" << endl;
    cout << "REG NO\t\tAVAILABILITY\t\tCONTENTS OF BASE TABLE" << endl;
    cout << endl;

    for (int j = 0; j <= 8; j++)
    {
        if (strcmp(code[j][1], "USING") == 0)
        {
            strcpy(av, code[j][3]);
        }
    }

    count[0] = (int)av[0] - 48;
    if (av[1] != '\0')
    {
        count[1] = (int)av[1] - 48;
        count[2] = count[0] * 10 + count[1];
    }
    else
    {
        count[2] = count[0];
    }

    if (count[2] >= 0 && count[2] < 16)
    {
        avail[count[2]] = 'Y';
    }

    for (int k = 0; k < 16; k++)
    {
        cout << k << "\t\t" << avail[k] << endl;
    }

    cout << "\n"
         << endl;
    cout << "Continue..??" << endl;

    // ----------------------------------------------------------------------------------
    // --- PASS-II Simulation: Generating Output/Listing ---

    cin.get(); // Pause before displaying Pass II
    cout << "\n--------------------------------------------------------" << endl;
    cout << "PASS2 TABLE (Listing Simulation):" << endl
         << endl;
    cout << "LC\t\tLABLE\t\tOPCODE\t\tOPERAND" << endl;
    cout << "--------------------------------------------------------" << endl;

    loc = 0;
    for (int i = 0; i <= 8; i++)
    {
        cout << lc[i] << "\t\t";
        for (int j = 0; j <= 2; j++)
        {
            cout << code[i][j] << "\t\t";
        }

        cout << endl;
    }

    cout << "..." << endl;
    return 0;
}
