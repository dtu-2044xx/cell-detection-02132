#include <stdio.h>
#include <stdlib.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "cbmp.h"
#include "2dTo3D.h"
#include <time.h>
#include <string.h>

clock_t start, end;
double cpu_time_used;

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);
    
    start = clock();

    binaryThresF(binaryThres, input_image);

    char path[15];
    int count=0;
    unsigned short int cellCount = 0;

    int* x = (int*) malloc(sizeof(int));
    int* y = (int*) malloc(sizeof(int));
    char* isBlack = (char*) malloc(sizeof(char));

    char* erosionHappened = (char*) malloc(sizeof(char));

    while (erodeImage(binaryThres, erodedImage, erosionHappened)) {

        /*count = count+1;
        sprintf(path,"t%d.bmp",count);
        printf("%d", count);
        TwoToThree(erodedImage, output_image);
        write_bitmap(output_image, path);*/ 

        cellDetection(erodedImage, input_image, x, y, &cellCount, isBlack);

        memcpy(binaryThres, erodedImage, sizeof(erodedImage));
    }
    free(x);free(y);free(isBlack);free(erosionHappened);

    end = clock();
    cpu_time_used = end - start;
    
    printf("Total time: %f ms\n", cpu_time_used * 1000.0 /CLOCKS_PER_SEC);
    printf("%d", cellCount); 
    
    write_bitmap(input_image, "output.bmp");

    return 0;
}