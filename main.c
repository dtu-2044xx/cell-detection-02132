#include <stdio.h>
#include <stdlib.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "cbmp.h"
////#include "2dTo3D.h"////if deleting this line, delete the files as well
////#include <time.h>
#include <string.h>

////clock_t start, end;
////double cpu_time_used;

//Declaring the array to store the image ////(unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH];

unsigned char erodedImage[BMP_WIDTH][BMP_HEIGTH];

unsigned char output_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];

int main(int argc, char** argv) {

    //Load image from file and save in input_image
    read_bitmap(argv[1], input_image);
    
    //Make binaryThres from input_image based on whether the pixel is above or below the threshold
    binaryThresF(binaryThres, input_image);

    char path[15];
    int count=0;
    unsigned short int cellCount = 0;

    int x = 0;
    int y = 0;
    char isBlack;

    char erosionHappened;
    while (erodeImage(binaryThres, erodedImage, erosionHappened)) {

    char erosionHappened;
    ////start = clock();
    //Erode binaryThres and save result as erodedImage
    while (erodeImage(binaryThres, erodedImage, erosionHappened)) {
        ////
        /*count = count+1;
        sprintf(path,"t%d.bmp",count);
        printf("%d", count);
        TwoToThree(erodedImage, output_image);
        write_bitmap(output_image, path);*/ 
        //Delete detected cells on erodedImage and make crosses for detected cells on input_image
        cellDetection(erodedImage, input_image, x, y, &cellCount, isBlack);
        
        //Make binaryThres into erodedImage to not erode same image over and over again
        memcpy(binaryThres, erodedImage, sizeof(erodedImage));
    }

    ////end = clock();
    ////cpu_time_used = end - start;
    
    ////printf("Total time: %f ms\n", cpu_time_used * 1000.0 /CLOCKS_PER_SEC);
    
    ////Not sure whether or not to delete line below
    printf("%d", cellCount); 
    
    //Save input_image as 'output.bmp'
    write_bitmap(input_image, "output.bmp");

    return 0;
}
