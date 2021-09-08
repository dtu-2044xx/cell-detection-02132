#include "binaryThres.h"

#include <stdio.h>
#include "../readWriteBmp/cbmp.h"

void binaryThresF(unsigned char binaryThres[950][950][3], unsigned char greayscale[950][950][3]) {

    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
            for (int k=0; k<3; k++) {

                if (greayscale[i][j][k] <= 90) {
                    binaryThres[i][j][k] = 0;
                } else {
                   binaryThres[i][j][k] = 255;
                }
            }
        }
    }
}