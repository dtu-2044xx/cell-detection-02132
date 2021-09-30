#include <stdio.h>
#include "rgbToGreayscale.h"
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
#include "cbmp.h"
#include "2dTo3D.h"
#include <time.h>

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char greayscale_image[BMP_WIDTH][BMP_HEIGTH];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char cellsRemoved[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);

    clock_t start, end;
    double cpu_time;
    start = clock();

    rgbToGreayscale(input_image, greayscale_image);

    binaryThresF(binaryThres, greayscale_image);
end = clock();
cpu_time = end - start;
printf("Total time: %f ms\n", cpu_time * 1000.0 /CLOCKS_PER_SEC);
    erodeImage(binaryThres, erodedImage);

    char path[15];
    int count=0;
    int cellCount =0;

    do {
        count = count+1;
        sprintf(path,"%d.bmp",count);
        //printf("%d", count);

        /*
        TwoToThree(erodedImage, output_image);
        sprintf(path, "%d-before.bmp", count-1);
        write_bitmap(output_image, path);
        sprintf(path, "%d-later.bmp", count);
        */
        cellCount += cellDetection(erodedImage, input_image);


        //TwoToThree(erodedImage, output_image);
        //write_bitmap(output_image, path);
        //write_bitmap(input_image, path);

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