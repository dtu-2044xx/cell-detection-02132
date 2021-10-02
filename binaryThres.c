#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "cbmp.h"
#include "binaryThres.h"

#define maxIntensity 256
#define totalPixels BMP_WIDTH*BMP_HEIGTH

void binaryThresF(unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH], unsigned char input_image[BMP_WIDTH][BMP_WIDTH][BMP_CHANNELS]) {

    // Variables used for calculations.
    float Wb=0, Wf=0, ub=0, uf=0, var=0, maxVar=0;
    unsigned int WbSum = 0, WfSum = 0, ubSum = 0, ufSum = 0;
    unsigned char threshold=0;
    unsigned int* histogram = (unsigned int*) calloc(256, sizeof(unsigned int));
    unsigned char* greayscale = (unsigned char*) malloc((950*950)*sizeof(unsigned char));

    //Make the original image grayscale, and creating histogram for Otsu's method.
    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            greayscale[i*950+j] = ((input_image[i][j][0] + input_image[i][j][1] + input_image[i][j][2])>>2);
            int value = greayscale[i*950+j];
            histogram[value]++;
        }
    }

    // The following two for-loops is an implementation of Otsu's method.
    for (int i=0; i<maxIntensity; i++) {
        ufSum += i*histogram[i];
    }

    for (int t=0; t<maxIntensity; t++) {

        WbSum += histogram[t];
        WfSum = totalPixels-WbSum;

        if (WbSum == 0 || WfSum == 0) continue;

        Wb = (float) WbSum/totalPixels;
        Wf = (float) WfSum/totalPixels;

        ubSum += t*histogram[t];

        ub = (float) ubSum/WbSum;
        uf = (float) (ufSum-ubSum)/WfSum;

        var = Wb*Wf*pow((ub-uf),2);

        if (var > maxVar) {
            threshold = t;
            maxVar = var;
        }
    }

    free(histogram);

    //Use the threshold from Otsu to create the binary image.
    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            if (greayscale[i*950+j] > threshold) {
                binaryThres[i][j] = 255;
            } else {
                binaryThres[i][j] = 0;
            }
        }
    }
    free(greayscale);
}
