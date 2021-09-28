#include <stdio.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
#include "cbmp.h"
#include "2dTo3D.h"

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH]; // change to binaryThres[950][(950/8)+1]

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char cellsRemoved[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {


    //Load image from file
    read_bitmap(argv[1], input_image);
    binaryThresF(input_image, binaryThres);

    erodeImage(binaryThres, erodedImage);

    char path[15];
    int count = 0;
    int cellCount = 0;



    do {
        cellCount += cellDetection(erodedImage, input_image);
        printf("%d\n", cellCount);
        for (int i=0; i<950; i++){
            for (int j=0; j<120; j++){
                cellsRemoved[i][j] = erodedImage[i][j];
            }
        }

    } while (erodeImage(cellsRemoved, erodedImage));

    write_bitmap(input_image, "output.bmp");


    printf("%d", cellCount);
    printf("\ndone");
    return 0;
}
