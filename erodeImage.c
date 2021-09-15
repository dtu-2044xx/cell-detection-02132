#include "erodeImage.h"
#include "cbmp.h"

char erodeImage(unsigned char binaryThres[BMP_HEIGTH][BMP_WIDTH], unsigned char eroded[BMP_HEIGTH][BMP_WIDTH]) {

    char erosionHappened = 0;

    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {

            eroded[i][j] = binaryThres[i][j];

            if (binaryThres[i][j] == 255) {
                
                if (i==0 && j==0) {

                    if (
                        binaryThres[i+1][j] == 0 ||
                        binaryThres[i][j+1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                } else if (i==0 && j==949) {

                    if (
                        binaryThres[i][j-1] == 0 ||
                        binaryThres[i+1][j] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                } else if (i==949 && j==0) {

                    if (
                        binaryThres[i-1][j] == 0 ||
                        binaryThres[i][j+1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }


                } else if (i==949 && j==949) {

                    if (
                        binaryThres[i-1][j] == 0 ||
                        binaryThres[i][j-1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }


                } else if (i == 0) {

                    if (
                        binaryThres[i][j-1] == 0 ||
                        binaryThres[i][j+1] == 0 ||
                        binaryThres[i+1][j] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }


                } else if (i==949) {

                    if (
                        binaryThres[i][j-1] == 0 ||
                        binaryThres[i][j+1] == 0 ||
                        binaryThres[i-1][j] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                } else if (j == 0) {

                    if (
                        binaryThres[i-1][j] == 0 ||
                        binaryThres[i+1][j] == 0 ||
                        binaryThres[i][j+1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                } else if (j==949) {

                    if (
                        binaryThres[i-1][j] == 0 ||
                        binaryThres[i+1][j] == 0 ||
                        binaryThres[i][j-1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                } else {

                    if (
                        binaryThres[i+1][j] == 0 ||
                        binaryThres[i][j+1] == 0 ||
                        binaryThres[i-1][j] == 0 ||
                        binaryThres[i][j-1] == 0
                    ) {
                        eroded[i][j] = 0;
                        erosionHappened = 1;
                    }

                }

            }

        }
    }

    return erosionHappened;

}