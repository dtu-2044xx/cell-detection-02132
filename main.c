#include <stdio.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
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

unsigned char cellsRemoved[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);

    start = clock();
    binaryThresF(binaryThres, input_image);
    end = clock();
    cpu_time_used = end - start;
    printf("Total time: %f ms\n", cpu_time_used * 1000.0 /CLOCKS_PER_SEC);

    erodeImage(binaryThres, erodedImage);

    char path[15];
    int count=0;
    unsigned short int cellCount = 0;

    do {
        cellCount += cellDetection(erodedImage, input_image);

        for (int i=0; i<BMP_HEIGTH; i++) {
            for (int j=0; j<BMP_WIDTH; j++) {
                cellsRemoved[i][j] = erodedImage[i][j];
            }
        }

    } while (erodeImage(cellsRemoved, erodedImage));

   printf("%d", cellCount); 
   write_bitmap(input_image, "output.bmp");

    return 0;
}