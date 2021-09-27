#include "binaryThres.h"
#include <stdio.h>
#include <math.h>
#include "cbmp.h"

// skip rgbToGreayscale function and convert during binary thres.
    // The greyscale value gets checked twice, computing it twice seems unnecesarry

// Otsu is slower but finds some cells than the constant threshold. It doesn't count as many dublicates but can ignore obvious cells too.

// save greayscale in an array on the heap. Use malloc and free afterwards.

void binaryThresF(unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH], unsigned char greayscale[BMP_WIDTH][BMP_HEIGTH]) {
    
/*
    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
                if (greayscale[i][j] <= 90) {
                    binaryThres[i][j] = 0;
                } else {
                   binaryThres[i][j] = 255;
                }
    } 
}*/


    double Wb=0, Wf=0, ub=0, uf=0, var=0, maxVar=0;
    int threshold=0, maxIntensity = 256, totalPixels = BMP_WIDTH*BMP_HEIGTH;
    unsigned short int histogram[256];

    for (int i=0; i<maxIntensity; i++) {
        histogram[i] = 0;
    }

    int control = 0;
    int value;

    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            value = greayscale[i][j];
            histogram[value]++;
        }
    }

    int WbSum=0;
    int WfSum = 0;
    int ubSum = 0;
    int ufSum = 0;

    for (int i=0; i<maxIntensity; i++) {
        ufSum += i*histogram[i];
    }

    for (int t=0; t<maxIntensity; t++) {

        WbSum += histogram[t];
        WfSum = totalPixels-WbSum;

        if (WbSum == 0 || WfSum == 0) continue;

        Wb = (double) WbSum/totalPixels;
        Wf = (double) WfSum/totalPixels;

        ubSum += t*histogram[t];

        ub = (double) ubSum/WbSum;
        uf = (double) (ufSum-ubSum)/WfSum;

        var = Wb*Wf*pow((ub-uf),2);

        if (var > maxVar) {
            threshold = t;
            maxVar = var;
        }
    }

     for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            if (greayscale[i][j] > threshold) {
                binaryThres[i][j] = 255;
            } else {
                binaryThres[i][j] = 0;
            }
        }
    }
}