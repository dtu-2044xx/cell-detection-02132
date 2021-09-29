#include "rgbToGreayscale.h"
#include <stdio.h>
#include "cbmp.h"

int bitAvg1(int x, int y, int z) {
    return (x+y+z)>>2;
}

void rgbToGreayscale(unsigned char input_image[BMP_WIDTH][BMP_WIDTH][BMP_CHANNELS], unsigned char greayscale[950][950]) {

    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
                greayscale[i][j] = bitAvg1(input_image[i][j][0] , input_image[i][j][1] , input_image[i][j][2]);
        }
    }
}