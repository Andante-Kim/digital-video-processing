#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 176
#define HEIGHT 144

#define Clip(x) (x < 0 ? 0 : (x > 255 ? 255 : x))

typedef unsigned char BYTE;

BYTE** MemAlloc_2D(int width, int height);    // 2D memor
void MemFree_2D(BYTE** arr, int height);     // 2D memor

int Read_Frame(FILE *fp_in, BYTE** img_in, int width, int height);
void Write_Frame(FILE *fp_out, BYTE** img_in, int width, int height);
void RGB_to_YUV(BYTE** img_in, BYTE** img_out, int width, int height);
void YUV_to_RGB(BYTE** img_in, BYTE** img_out, int width, int height);

int main() {
    FILE *fp_in = fopen("Suzie_CIF_176x144.raw", "rb");  // in file
    if(!fp_in) {
        printf("file is not exist");
    }
    FILE *fp_out1 = fopen("[YUB]Suzie_CIF_176x144.yuv", "wb");  // out yuv file
    FILE *fp_out2 = fopen("[RGB]Suzie_CIF_176x144.rgb", "wb");  // out RGB file
    
    BYTE **img_out, **img_in; // in : RGB     out: YUV,RGB
    int size = 1;   // loop condition


    img_out = MemAlloc_2D(WIDTH, HEIGHT * 3); // YUV memory
    img_in = MemAlloc_2D(WIDTH, HEIGHT * 3);  // RGB memory

    while(size = Read_Frame(fp_in, img_in, WIDTH, HEIGHT * 3))  // Loop
    {
        RGB_to_YUV(img_in, img_out, WIDTH, HEIGHT);
        Write_Frame(fp_out1, img_out, WIDTH, HEIGHT * 3);

        YUV_to_RGB(img_out, img_in, WIDTH, HEIGHT);
        Write_Frame(fp_out2, img_in, WIDTH, HEIGHT * 3);
    }

    MemFree_2D(img_out, HEIGHT * 3);
    MemFree_2D(img_in, HEIGHT * 3);

    fclose(fp_in);
    fclose(fp_out1);
    fclose(fp_out2);

    return 0;
}

BYTE** MemAlloc_2D(int width, int height)
{
    BYTE** arr;
    int i;

    arr = (BYTE**)malloc(sizeof(BYTE*) * height);
    for (i = 0; i < height; i++)
        arr[i] = (BYTE*)malloc(sizeof(BYTE) * width);

    return arr;
}

void MemFree_2D(BYTE** arr, int height)     // 2D memory free
{
    int i;
    for (i = 0; i < height; i++){
        free(arr[i]);
    }
    free(arr);
}

// 1 frame read from input file
int Read_Frame(FILE *fp_in, BYTE** img_in, int width, int height)
{
    int i, size = 0;

    for (i = 0; i < height; i++)
        size += fread(img_in[i], sizeof(BYTE), width, fp_in);  // accumulate the reading size

    return size;
}

// 1 frame write on output file
void Write_Frame(FILE* fp_out, BYTE** img_in, int width, int height)
{
    int i;

    for (i = 0; i < height; i++)
        fwrite(img_in[i], sizeof(BYTE), width, fp_out);    // write on the output file
}

void RGB_to_YUV(BYTE** img_in, BYTE** img_out, int width, int height)
{
    for(int i = 0; i < height; i++){
        for(int k = 0; k < width; k++){
            img_out[width][height] = ((66*img_in[width][height] + 129*img_in[width][height*2] + 25*img_in[width][height*3] + 128) >> 8) + 16;
            img_out[width][height * 2] = ((-38*img_in[width][height] - 74*img_in[width][height*2] + 112*img_in[width][height*3] + 128) >> 8) + 128;
            img_out[width][height * 3] = ((112*img_in[width][height] - 94*img_in[width][height*2] - 18*img_in[width][height*3] + 128) >> 8) + 128;
        }
    }
    
}

void YUV_to_RGB(BYTE** img_in, BYTE** img_out, int width, int height)
{
    int c, d, e;

    for(int i = 0; i < height; i++){
        for(int k = 0; k < width; k++){
            c = img_in[width][height] - 16;
            d = img_in[width][height * 2] - 128;
            e = img_in[width][height * 3] - 128;

            img_out[width][height] = Clip((298*c + 409*e + 128) >> 8);
            img_out[width][height * 2] = Clip((298*c - 100*d - 208*e + 128) >> 8);
            img_out[width][height * 3] = Clip((298*c + 516*d + 128) >> 8);
        }
    }
}