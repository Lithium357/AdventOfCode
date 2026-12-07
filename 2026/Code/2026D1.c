#include <stdio.h>

//Compile with "gcc 2026/Code/2026D1.c -std=c23 -O2 -o 2026D1.exe" needs GCC 15.1.0 or higher because of #embed

int main(void){
    char Input[] = {
        #embed "../Inputs/inputD1.txt" //if VScode gets mad at this its just because inteliesense doesnt know what to do when you do cool shit, itll compile fine assuming GCC is up to date
        , '\0' //needs to be on a newline because C sucks :(, still better than python tho! (technically doesnt need to be on a newline but its cleaner this way, imo at least)
    };

    int Numbers[sizeof(Input)];
    int Count = 0;
    int Offset = 0;
    int Length;

    while (Count < sizeof(Input) &&
           sscanf(Input + Offset, "%d%n", &Numbers[Count], &Length) == 1){
        Offset += Length;
        Count++;
    }

    for (int Index = 1; Index < Count; Index++){
        int Hold = Numbers[Index];
        int Jmp = Index - 1; //yes, Jmp is an asm reference, ik im swag you dont need to remind me

        while (Jmp >= 0 && Numbers[Jmp] > Hold){
            Numbers[Jmp + 1] = Numbers[Jmp];
            Jmp--;
        }

        Numbers[Jmp + 1] = Hold;
    }

    if (Count == 0){
        return 1;
    }

    int DedupeValueHold = Numbers[0];
    int WriteIndex = 1;

    for (int Index = 1; Index < Count; Index++){
        if (Numbers[Index] != DedupeValueHold){
            DedupeValueHold = Numbers[Index];
            Numbers[WriteIndex] = DedupeValueHold;
            WriteIndex++;
        }
    }

    Count = WriteIndex;

    if (Count < 3){
        return 1;
    }

    int HighMultiplied = Numbers[Count - 1] * Numbers[Count - 2] * Numbers[Count - 3];

    int LowMultiplied = Numbers[0] * Numbers[1] * Numbers[2];

    printf("High multiplied single: %d\n", HighMultiplied);
    printf("Low multiplied single: %d\n", LowMultiplied);

    return 0;
}