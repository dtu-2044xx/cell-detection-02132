#include "rgbToGreayscale.h"
#include <stdio.h>
#include "../readWriteBmp/cbmp.h"

void rgbToGreayscale(unsigned char input_image[BMP_WIDTH][BMP_WIDTH][BMP_CHANNELS], unsigned char greayscale[950][950][3]) {

    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
            for (int k=0; k<3; k++) {

                greayscale[i][j][k] = (input_image[i][j][0] + input_image[i][j][1] + input_image[i][j][2])/3;
                
            }
        }
    }



}