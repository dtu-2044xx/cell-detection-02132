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
unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);
    binaryThresF(input_image, binaryThres);

    int count = 0;
    int cellCount = 0;
    while(erodeImage(binaryThres, erodedImage)){
        cellCount += cellDetection(erodedImage, input_image);
        for (int i=0; i<950; i++){
            for (int j=0; j<120; j++){
                binaryThres[i][j] = erodedImage[i][j];
            }
        }
    }

    write_bitmap(input_image, "output.bmp");
    printf("\n%d", cellCount);
    printf("\ndone");
    return 0;
}
