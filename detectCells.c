#include "detectCells.h"
#include "cbmp.h"
#include <stdio.h>

int cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS]) {

    unsigned char mask = 1;
    unsigned int x, y;


    unsigned char detectSize = 14;
    for (int i=0; i<BMP_HEIGTH-detectSize; i++){
        unsigned char isblack = 1;
        for (int j=0; j<BMP_WIDTH-detectSize; j++){

            unsigned char clearFrame = 1;
            for (y=0; y<detectSize; (0<x && x<detectSize-1) ? y=y+detectSize-1 : y++) {
                for (x=0; x<detectSize; (0<y && y<detectSize-1) ? x=x+detectSize-1 : x++){

                    
                    //if(erodedImage[y+i][(x+j)%8] & 
                }
            }
        }
    }

    

    /*
    int detectSize = 14;
    int x = 0;
    int y = 0;
    int cellCount = 0;
    int cross = 20;
    char isBlack;
    char clearFrame;

    for (int i=0; i<BMP_HEIGTH-detectSize; i++){
        isBlack = 1;
        for (int j=0 ; j<BMP_WIDTH-detectSize; j++){

            clearFrame = 1;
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
                            isBlack = 0;
                            cellDetected=1;
                            cellCount++;
                        }

                        erodedImage[y+i][x+j] = 0;
                    } 
                }

                
                if(isBlack && j < BMP_WIDTH-2*detectSize) {
                    j = j + detectSize-4;
                }
                
            }
            
        }
        
        if(isBlack && i < BMP_HEIGTH-2*detectSize) {
           i = i + detectSize-4;
        }
        
        
    }
    */


    //printf("\tfound %d cells\n", cellCount);
    return cellCount;
}