#include "cbmp.h"
#include "2dTo3D.h"
#include <stdio.h>

void TwoToThree(unsigned char input[BMP_HEIGTH][BMP_WIDTH], unsigned char output[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS]) {
    
    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            for (int k=0; k<BMP_CHANNELS; k++) {
                output[i][j][k] = input[i][j];
            }
        }
    }

}