#include <stdio.h>
#include <torch/torch.h>

//LIBtorch because yall can suck it, GPU accelerated because I <3 ML nonsense

//Compile using CMake with ROCm-enabled LibTorch

int main(void){
    static char Input[] = {
        #embed "../Inputs/inputD3.txt" //if VScode gets mad at this its just because inteliesense doesnt know what to do when you do cool shit, itll compile fine assuming GCC is up to date
        , '\0' //needs to be on a newline because C sucks :(, still better than python tho! (technically doesnt need to be on a newline but its cleaner this way, imo at least)
    };

    int Part;
    int Width = 0;
    int Height = 0;
    int CharacterCount = 0;

    printf("Which part to solve? (1 or 2)\n");

    if(scanf("%d", &Part) != 1){
        return 1;
    }

    if(Part != 1 && Part != 2){
        return 1;
    }

    if(!torch::cuda::is_available()){
        printf("GPU unavailable\n");
        return 1;
    }

    torch::NoGradGuard NoGrad;
    torch::Device Device(torch::kCUDA);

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

    static char Field[sizeof(Input)];

    int WriteIndex = 0;

    for(int Index = 0; Input[Index] != '\0'; Index++){
        if(Input[Index] == '#'){
            Field[WriteIndex++] = 1;
        }
        else if(Input[Index] == '.'){
            Field[WriteIndex++] = 0;
        }
    }

    torch::Tensor Grid = torch::from_blob(Field, {Height, Width}, torch::TensorOptions().dtype(torch::kInt8)).to(Device).to(torch::kBool);
    torch::Tensor SquareCount = torch::zeros({}, torch::TensorOptions().dtype(torch::kInt64).device(Device));

    printf("GPU available\n");
    printf("Field dimensions: %d x %d\n", Width, Height);

    for(int DX = 1; DX < Width && DX < Height; DX++){
        int MaxDY = 0;

        if(Part == 2){
            MaxDY = Height - DX - 1;

            if(Width - DX - 1 < MaxDY){
                MaxDY = Width - DX - 1;
            }
        }

        for(int DY = 0; DY <= MaxDY; DY++){
            int SearchWidth = Width - DX - DY;
            int SearchHeight = Height - DX - DY;

            torch::Tensor Seed = Grid.slice(0, 0, SearchHeight).slice(1, DY, DY + SearchWidth);
            torch::Tensor CornerA = Grid.slice(0, DY, DY + SearchHeight).slice(1, DX + DY, DX + DY + SearchWidth);
            torch::Tensor CornerB = Grid.slice(0, DX, DX + SearchHeight).slice(1, 0, SearchWidth);
            torch::Tensor CornerC = Grid.slice(0, DX + DY, DX + DY + SearchHeight).slice(1, DX, DX + SearchWidth);

            SquareCount += (Seed & CornerA & CornerB & CornerC).sum(torch::kInt64);
        }
    }

    printf("Total squares: %ld\n", SquareCount.item<int64_t>());

    return 0;
}