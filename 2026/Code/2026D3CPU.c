#include <stdio.h>

//Compile with 'gcc 2026/Code/2026D3CPU.c -std=c23 -O3 "-Wl,--stack,67108864" -o 2026D3CPU.exe' needs GCC 15.1.0 or higher because of #embed

int main(void){
    static char Input[] = {
        #embed "../Inputs/inputD3.txt" //if VScode gets mad at this its just because inteliesense doesnt know what to do when you do cool shit, itll compile fine assuming GCC is up to date
        , '\0' //needs to be on a newline because C sucks :(, still better than python tho! (technically doesnt need to be on a newline but its cleaner this way, imo at least)
    };

    int Part;
    int Width = 0;
    int Height = 0;
    int CharacterCount = 0;
    int SquareCount = 0;

    printf("Which part to solve? (1 or 2)\n");

    if(scanf("%d", &Part) != 1){
        return 1;
    }

    if(Part != 1 && Part != 2){
        return 1;
    }

    for(int Index = 0; Input[Index] != '\0'; Index++){
        if(Input[Index] == '\n'){
            break;
        }

        if(Input[Index] != '\r'){
            Width++;
        }
    }

    if(Width == 0){
        return 1;
    }

    for(int Index = 0; Input[Index] != '\0'; Index++){
        if(Input[Index] == '#' || Input[Index] == '.'){
            CharacterCount++;
        }
    }

    if(CharacterCount == 0 || CharacterCount % Width != 0){
        return 1;
    }

    Height = CharacterCount / Width;

    char Field[Height][Width]; //intelisense is getting mad here too because its dumb, and because it doesnt like dynamic array sizing for some reason lol

    int X = 0;
    int Y = 0;

    for(int Index = 0; Input[Index] != '\0'; Index++){
        if(Input[Index] != '#' && Input[Index] != '.'){
            continue;
        }

        Field[Y][X] = Input[Index];
        X++;

        if(X == Width){
            X = 0;
            Y++;
        }
    }

    for(int SeedY = 0; SeedY < Height; SeedY++){
        for(int SeedX = 0; SeedX < Width; SeedX++){
            if(Field[SeedY][SeedX] != '#'){
                continue;
            }

            for(int DX = 1;
                SeedX + DX < Width &&
                SeedY + DX < Height;
                DX++){

                int MaxDY = 0;

                if(Part == 2){
                    MaxDY = SeedX;

                    if(Height - SeedY - DX - 1 < MaxDY){
                        MaxDY = Height - SeedY - DX - 1;
                    }
                }

                for(int DY = 0; DY <= MaxDY; DY++){
                    if(Field[SeedY + DY][SeedX + DX] != '#'){
                        continue;
                    }

                    if(Field[SeedY + DX][SeedX - DY] != '#'){
                        continue;
                    }

                    if(Field[SeedY + DX + DY][SeedX + DX - DY] == '#'){
                        SquareCount++;
                    }
                }
            }
        }
    }

    printf("Total squares: %d\n", SquareCount);

    return 0;
}