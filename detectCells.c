#include "detectCells.h"
#include "cbmp.h"
#include <stdio.h>

#define detectSize 14
#define cross 10

int cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS], int x, int y, unsigned short int* cellCount, char isBlack) {

    for (int i=0; i<BMP_HEIGTH-detectSize; i++){
        isBlack = 1;
        for (int j=0 ; j<BMP_WIDTH-detectSize; j++){
            ////Why is clearFrame initialized here when isBlack isn't?
            int clearFrame = 1;
            for (y=0; y<detectSize; (0<x && x<detectSize-1) ? y+=detectSize-1 : y++){
                for (x=0; x<detectSize; (0<y && y<detectSize-1) ? x+=detectSize-1 : x++){

                    if(erodedImage[y+i][x+j] == 255){
                        x = detectSize;
                        y = detectSize;
                        clearFrame = 0;
                    }
                }
            }
            //The entire exclusion frame is black, so check if there is a cell in the detection area
            if (clearFrame){
                ////same as 13, Why is cellDetected initialized here when isBlack isn't?
                char cellDetected = 0;
                for (y=1; y<detectSize-1; y++){
                    for(x=1; x<detectSize-1; x++){
                        //A cell is found within the detection area, so mark a cross on the original image (called input_image in main.c)
                        if (!cellDetected && erodedImage[y+i][x+j] == 255) {
                            ////printf("There is a cell at (%d, %d)\n", y+i, x+j);
                            for (int t=-1; t<=1; t++){
                                for (int k=y+i-cross; k<y+i+cross; k++){
                                    if(0<=k+t && k+t<950){
                                        OGImage[k][x+j+t][0] = 255;
                                        OGImage[k][x+j+t][1] = 0;
                                        OGImage[k][x+j+t][2] = 0;

                                    }
                                }
                                
                                for (int k=x+j-cross; k<x+j+cross; k++){
                                    if(0<=k+t && k+t<950){
                                        OGImage[y+i+t][k][0] = 255;
                                        OGImage[y+i+t][k][1] = 0;
                                        OGImage[y+i+t][k][2] = 0;
                                    }
                                }
                            }
                            //The cell should only be counted once
                            isBlack = 0;
                            cellDetected=1;
                            (*cellCount)++;
                        }
                        //Make the entire detection area black so the cell is not found again next time
                        erodedImage[y+i][x+j] = 0;
                    } 
                }
                //If both the exclusion frame and the detection area is black, there is no need to check again
                if(isBlack && j < BMP_WIDTH-2*detectSize) {
                    j += detectSize-4;
                }
            }
        }
        
        /*if(isBlack && i < BMP_HEIGTH-2*detectSize) {
           i = i + detectSize-4;
        }*/
        
        
    }
    return 0;
}
