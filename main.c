#include <stdio.h>
#include "rgbToGreayscale.h"
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
#include "cbmp.h"
#include "2dTo3D.h"

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char greayscale_image[BMP_WIDTH][BMP_HEIGTH];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

void main(int argc, char** argv) {

    //Load image from file
    read_bitmap(argv[1], input_image);

    rgbToGreayscale(input_image, greayscale_image);

    binaryThresF(binaryThres, greayscale_image);

    TwoToThree(binaryThres, output_image);

    write_bitmap(output_image, argv[2]);

}