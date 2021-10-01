#include "binaryThres.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "cbmp.h"

#define maxIntensity 256
#define totalPixels BMP_WIDTH*BMP_HEIGTH

int bitAvg(int x, int y, int z) {
    return (x+y+z)>>2;
}
//Converts the array input_image into an array of only black/white (values of 255 or 0)
void binaryThresF(unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH], unsigned char input_image[BMP_WIDTH][BMP_WIDTH][BMP_CHANNELS]) {

    float Wb=0, Wf=0, ub=0, uf=0, var=0, maxVar=0;
    unsigned char threshold=0;
    unsigned long int* histogram = (unsigned long int*) calloc(256, sizeof(unsigned long int));
    unsigned char* greayscale = (unsigned char*) malloc((950*950)*sizeof(unsigned char));
    unsigned long int WbSum = 0, WfSum = 0, ubSum = 0, ufSum = 0;

    if (greayscale == NULL) exit(0);
    //Make the array greayscale. Contains a value of 0 to 255 for every pixel
    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            greayscale[i*950+j] = bitAvg(input_image[i][j][0] , input_image[i][j][1] , input_image[i][j][2]);
            int value = greayscale[i*950+j];
            histogram[value]++;
        }
    }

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
    //Use greayscale to make an array where every pixel is 0 or 255 depending on whether or not its greasclale is above a threshold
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
