#include "detectCells.h"
#include "cbmp.h"
#include <stdio.h>

int cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS]) {

    char moveCapture = 0;
    int cellCount = 0;
    int size=14;
    int cross = 20;

    for (int i=0; i<BMP_HEIGTH-size; i++) {
        moveCapture=0;

        for (int j=0; j<BMP_WIDTH-size; j++) {

            moveCapture=0;

            for (int k=j; k<j+size; k++) {
                if (erodedImage[i][k] == 255) {
                    moveCapture = 1;
                    break;
                } 
            }
            if (moveCapture) continue;
            for (int k=j; k<j+size; k++) {
                if (erodedImage[i+size-1][k] == 255) {
                    moveCapture = 1;
                    break;
                } 
            }
            if (moveCapture) continue;
            for (int k=i; k<i+size; k++) {
                if (erodedImage[k][j] == 255) {
                    moveCapture = 1;
                    break;
                } 
            }
            if (moveCapture) continue;
            for (int k=i; k<i+size; k++) {
                if (erodedImage[k][j+size-1] == 255) {
                    moveCapture = 1;
                    break;
                } 
            }
            if (moveCapture) continue;

            // all borders are black
            if (!moveCapture) {
                char cellInArea = 0;
                for (int k=i+1; k<i+size-1; k++) {
                    for (int l=j+1; l<j+size-1; l++) {
                        if (!cellInArea && erodedImage[k][l] == 255) {
                            
                            for (int m=k-cross; m<k+cross; m++) {
                                if(0<=m && m<950){
                                    OGImage[m][l][0] = 255;
                                    OGImage[m][l][1] = 0;
                                    OGImage[m][l][2] = 0;
                                }
                            }
                            
                            for (int n=l-cross; n<l+cross; n++) {
                                if(0<=n && n<950){
                                    OGImage[k][n][0] = 255;
                                    OGImage[k][n][1] = 0;
                                    OGImage[k][n][2] = 0;
                                }
                            }
                            
                            cellInArea=1;
                        }
                        erodedImage[k][l] = 0;
                    }
                }
                if (cellInArea) cellCount++;
            }

        }
    }
    return cellCount;
}