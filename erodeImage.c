#include "erodeImage.h"
#include "cbmp.h"
#include <stdio.h>

char erodeImage(unsigned char binaryThres[BMP_HEIGTH][BMP_WIDTH], unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH]) {

    char erosionHappened = 0;

    for (int i=0; i<950; i++){
        for (int j=0; j<120; j++){
            erodedImage[i][j] = binaryThres[i][j];
        }
    }

    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {

            if (binaryThres[i][j/8] & 1<<(7 - (j%8))){
                
                if
                (
                    (i > 0   && !(binaryThres[i-1][j/8]     & 1<<(7 - (j%8))))     ||
                    (i < 949 && !(binaryThres[i+1][j/8]     & 1<<(7 - (j%8))))     ||
                    (j > 0   && !(binaryThres[i][(j-1)/8]   & 1<<(7 - ((j-1)%8)))) ||
                    (j < 949 && !(binaryThres[i][(j+1)/8]   & 1<<(7 - ((j+1)%8))))    
                )    
                {
                    erodedImage[i][j/8] = erodedImage[i][j/8] ^ 1 << (7 - (j%8));
                    erosionHappened = 1;
                }

            }
        }
    }

    /*
    for (int i=0; i<200; i++){
        for (int j=0; j<50; j++){
            printf("%-2d", (erodedImage[i][j/8] & 1 << (7 - (j%8))) ? 1 : 0);
        }
        printf("\n");
    }
    printf("\n");
    */

    return erosionHappened;
}