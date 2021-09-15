#include "binaryThres.h"
#include <stdio.h>
#include "cbmp.h"

void binaryThresF(unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH], unsigned char greayscale[BMP_WIDTH][BMP_HEIGTH]) {

    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
                if (greayscale[i][j] <= 90) {
                    binaryThres[i][j] = 0;
                } else {
                   binaryThres[i][j] = 255;
                }
        }
    }
}