#include "detectCells.h"
#include "cbmp.h"
#include <stdio.h>

int cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS]) {

    int detectSize = 20;
    int x = 0;
    int y = 0;
    int cellCount = 0;
    int cross = 20;

    for (int i=0; i<BMP_HEIGTH-detectSize; i++){
        for (int j=0; j<BMP_WIDTH-detectSize; j++){

            int clearFrame = 1;
            for (y=0; y<detectSize; (0<x && x<detectSize-1) ? y=y+detectSize-1 : y++){
                for (x=0; x<detectSize; (0<y && y<detectSize-1) ? x=x+detectSize-1 : x++){

                    if(erodedImage[y+i][x+j] == 255){
                        x = detectSize;
                        y = detectSize;
                        clearFrame = 0;
                    } 

                }
            }
            
            if (clearFrame){
                char cellDetected = 0;
                for (y=1; y<detectSize-1; y++){
                    for(x=1; x<detectSize-1; x++){

                        if (!cellDetected && erodedImage[y+i][x+j] == 255) {
                            //printf("There is a cell at (%d, %d)\n", y+i, x+j);

                            for (int k=y+i-cross; k<y+i+cross; k++){
                                if(0<=k && k<950){
                                    OGImage[k][x+j][0] = 255;
                                    OGImage[k][x+j][1] = 0;
                                    OGImage[k][x+j][2] = 0;
                                }
                            }
                            
                            for (int k=x+j-cross; k<x+j+cross; k++){
                                if(0<=k && k<950){
                                    OGImage[y+i][k][0] = 255;
                                    OGImage[y+i][k][1] = 0;
                                    OGImage[y+i][k][2] = 0;
                                }
                            }

                            cellDetected=1;
                            cellCount++;
                        }

                        erodedImage[y+i][x+j] = 0;
                    } 
                }
            }
            
        }
        
    }

    return cellCount;
}