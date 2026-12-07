#include <stdio.h>

//Compile with "gcc 2026/Code/2026D2.c -std=c23 -O2 -o 2026D2.exe" needs GCC 15.1.0 or higher because of #embed

int main(void){
    char InputWord[] = {
        #embed "../Inputs/inputD2.txt" //if VScode gets mad at this its just because inteliesense doesnt know what to do when you do cool shit, itll compile fine assuming GCC is up to date
        , '\0' //needs to be on a newline because C sucks :(, still better than python tho! (technically doesnt need to be on a newline but its cleaner this way, imo at least)
    };

    char RailWord[] = "roygbv";
    char SortRailWord[] = "rvbgyo";

    int Part;
    int RailIndex = 0;
    int TotalDistance = 0;
    int ColorCount[6] = {0};
    int WriteIndex = 0;

    printf("Which part to solve? (1 or 2)\n");

    if(scanf("%d", &Part) != 1){
        return 1;
    }

    if(Part != 1 && Part != 2){
        printf("Invalid part\n");
        return 1;
    }

    if(Part == 2){
        for(int InputIndex = 0; InputWord[InputIndex] != '\0'; InputIndex++){
            for(int Index = 0; Index < 6; Index++){
                if(InputWord[InputIndex] == SortRailWord[Index]){
                    ColorCount[Index]++;
                    break;
                }
            }
        }

        for(int Index = 0; Index < 6; Index++){
            for(int Count = 0; Count < ColorCount[Index]; Count++){
                InputWord[WriteIndex] = SortRailWord[Index];
                WriteIndex++;
            }
        }

        InputWord[WriteIndex] = '\0';
    }

    for(int InputIndex = 0; InputWord[InputIndex] != '\0'; InputIndex++){
        if(InputWord[InputIndex] == '\n' || InputWord[InputIndex] == '\r'){
            continue;
        }

        int Distance = 0;

        do{
            RailIndex = (RailIndex + 1) % 6;
            TotalDistance++;
            Distance++;

            if(Distance == 6 && RailWord[RailIndex] != InputWord[InputIndex]){
                printf("Invalid character at index %d\n", InputIndex);
                return 1;
            }
        }while(RailWord[RailIndex] != InputWord[InputIndex]);
    }

    printf("Total distance: %d\n", TotalDistance);

    return 0;
}