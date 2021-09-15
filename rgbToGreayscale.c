#include "rgbToGreayscale.h"
#include <stdio.h>
#include "cbmp.h"

void rgbToGreayscale(unsigned char input_image[BMP_WIDTH][BMP_WIDTH][BMP_CHANNELS], unsigned char greayscale[950][950]) {

    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
                greayscale[i][j] = (input_image[i][j][0] + input_image[i][j][1] + input_image[i][j][2])/3;
        }
    }
}