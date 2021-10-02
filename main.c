#include <stdio.h>
#include <string.h>
#include <time.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "cbmp.h"

//Declaring the arrays to store the different images.
unsigned char   input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS],
                binaryThres[BMP_WIDTH][BMP_HEIGTH],
                erodedImage[BMP_WIDTH][BMP_HEIGTH];

int main(int argc, char** argv) {

    //Load image from file and save in input_image.
    read_bitmap(argv[1], input_image);
    
    /*clock_t start, end;
    double time;
    start = clock();*/

    //Make binaryThres from input_image based on whether the pixel is above or below a certain threshold.
    binaryThresF(binaryThres, input_image);

    // There can be a negative amount of cells, and it seems unlikely that there will be more than 2^16 cells in one image.
    unsigned short int cellCount = 0;

    // Variables used in cellDetection() and erodeImage() are allocated here, rather than allocated multiple time in the upcoming while loop.
    unsigned char x = 0, y = 0, isBlack, clearFrame, cellDetected, erosionHappened;

    //Erode binaryThres and save result as erodedImage
    while (erodeImage(binaryThres, erodedImage, erosionHappened)) {

        //Delete detected cells on erodedImage and make crosses for detected cells on input_image
        cellDetection(erodedImage, input_image, x, y, &cellCount, isBlack, clearFrame, cellDetected);
        
        //Make binaryThres into erodedImage to not erode same image over and over again
        memcpy(binaryThres, erodedImage, sizeof(erodedImage));
    }

    /*end = clock();
    time = end-start;
    printf("%f ms\n", time);*/
    
    // Print the final cell count.
    printf("%d cells were detected.\n", cellCount); 
    
    //Save input_image as 'output.bmp'.
    write_bitmap(input_image, "output.bmp");

    return 0;
}
