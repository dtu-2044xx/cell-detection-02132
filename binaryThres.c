#include "binaryThres.h"
#include <stdio.h>
#include "cbmp.h"

void binaryThresF(unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS], unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH]) {
    /*
    for (int i=0; i<950; i++){
        for(int j=0; j<120; j++){
            binaryThres[i][j] = 0;
        }
    }
    */
    for (int i=0; i<950; i++){
        for (int j=0; j<950; j++){
            if(*input_image[i][j] >= 90) {
                binaryThres[i][j/8] = binaryThres[i][j/8] | 1 << (7 - (j%8));
            }
        }
    }

    /*
    for (int i=0; i<200; i++){
        for (int j=0; j<50; j++){
            printf("%-2d", (binaryThres[i][j/8] & 1 << (7 - (j%8))) ? 1 : 0);
        }
        printf("\n");
    }
    printf("\n");
    */


}