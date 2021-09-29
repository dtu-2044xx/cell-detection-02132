#include <stdio.h>
#include "binaryThres.h"
#include "detectCells.h"
#include "erodeImage.h"
#include "generateOutput.h"
#include "cbmp.h"
#include "2dTo3D.h"

//Declaring the array to store the image (unsigned char = unsigned 8 bit)
unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS];
unsigned char binaryThres[BMP_WIDTH][(BMP_HEIGTH/8)+1];
unsigned char erodedImage[BMP_WIDTH][(BMP_HEIGTH/8)+1];


int main(int argc, char** argv) {
    int count = 0, cellCount = 0;

    printf("\n");
    for (int i=50; i<300; i++){
        for (int j=-100; j<1100; j++){
            if(j==100) {j=600; printf("\t");}
            if(j==950) {printf("\t");}
            printf("%-2c", erodedImage[j][i/8] & 1<<(7 - (i%8)) ? ' ' : '#' );
        }
        printf("\n");
    }
    printf("\n");

    //Load image from file
    read_bitmap(argv[1], input_image);

    printf("\n");
    for (int i=50; i<300; i++){
        for (int j=-100; j<1100; j++){
            if(j==100) {j=600; printf("\t");}
            if(j==950) {printf("\t");}
            printf("%-2c", erodedImage[j][i/8] & 1<<(7 - (i%8)) ? ' ' : '#' );
        }
        printf("\n");
    }
    printf("\n");

    binaryThresF(input_image, binaryThres);

    

    /*
    while(erodeImage(binaryThres, erodedImage)){

        printf("\n");
        for (int i=50; i<300; i++){
            for (int j=0; j<1100; j++){
                if(j==100) {j=500; printf("\t");}
                if(j==950) {printf("\t");}
                printf("%-2c", erodedImage[j][i/8] & 1<<(7 - (i%8)) ? ' ' : '#' );
            }
            printf("\n");
        }
        printf("\n");
        
        cellCount += cellDetection(erodedImage, input_image);
        for (int i=50; i<300; i++){
            for (int j=0; j<1100; j++){
                if(j==100) {j=500; printf("\t");}
                if(j==950) {printf("\t");}
                printf("%-2c", erodedImage[j][i/8] & 1<<(7 - (i%8)) ? '#' : ' ' );
            }
            printf("\n");
        }
        for (int i=0; i<950; i++){
            for (int j=0; j<(BMP_HEIGTH/8)+1; j++){
                binaryThres[i][j] = erodedImage[i][j];
            }
        }
    }
    */
    write_bitmap(input_image, "output.bmp");
    printf("\n%d", cellCount);
    printf("\ndone");
    return 0;
}
