#include <stdio.h>

#include "rgbToGreayscale/rgbToGreayscale.h"
#include "binaryThres/binaryThres.h"
/*#include "detectCells/detectCells.h"
#include "erodeImage/erodeImage.h"
#include "generateOutput/generateOutput.h"*/
#include "readWriteBmp/cbmp.h"

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char greayscale_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

void main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);

    rgbToGreayscale(input_image, greayscale_image);

    binaryThresF(binaryThres, greayscale_image);

    write_bitmap(binaryThres, argv[2]);

}