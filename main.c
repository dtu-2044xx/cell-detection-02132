#include <stdio.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
#include "cbmp.h"
#include "2dTo3D.h"

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char cellsRemoved[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);
    binaryThresF(input_image, binaryThres);
    erodeImage(binaryThres, erodedImage);
    cellDetection(erodedImage, input_image);

    char path[15];
    int count=0;
    int cellCount =0;



    /*
    do {
        count = count+1;
        sprintf(path,"%d.bmp",count);
        //printf("%d", count);

        cellCount += cellDetection(erodedImage, input_image);

        for (int i=0; i<BMP_HEIGTH; i++) {
            for (int j=0; j<BMP_WIDTH; j++) {
                cellsRemoved[i][j] = erodedImage[i][j];
            }
        }

    } while (erodeImage(cellsRemoved, erodedImage));
    */
    write_bitmap(input_image, "output.bmp");
    

    //printf("%d", cellCount); 
    printf("\ndone");
    return 0;
}