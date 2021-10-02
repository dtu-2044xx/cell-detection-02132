#include <stdio.h>
#include "rgbToGreayscale.h"
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "cbmp.h"
#include "2dTo3D.h"
#include <time.h>

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char greayscale_image[BMP_WIDTH][BMP_HEIGTH];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char cellsRemoved[BMP_WIDTH][BMP_HEIGTH];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);

    clock_t start, end;
    double cpu;
    start = clock();

    rgbToGreayscale(input_image, greayscale_image);

    binaryThresF(binaryThres, greayscale_image);

    erodeImage(binaryThres, erodedImage);

    int cellCount =0;

    do {
        cellCount += cellDetection(erodedImage, input_image);

        for (int i=0; i<BMP_HEIGTH; i++) {
            for (int j=0; j<BMP_WIDTH; j++) {
                cellsRemoved[i][j] = erodedImage[i][j];
            }
        }

    } while (erodeImage(cellsRemoved, erodedImage));

    end = clock();
    cpu = end-start;
    printf("Total time: %f ms\n", cpu * 1000.0 /CLOCKS_PER_SEC);

   printf("%d", cellCount); 
   write_bitmap(input_image, "output.bmp");

    return 0;
}