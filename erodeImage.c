#include "erodeImage.h"
#include "cbmp.h"
#include <stdio.h>

char erodeImage(unsigned char binaryThres[BMP_HEIGTH][BMP_WIDTH], unsigned char eroded[BMP_HEIGTH][BMP_WIDTH]) {

    char erosionHappened = 0;

    /*
    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {

            eroded[i][j] = binaryThres[i][j];

            if (binaryThres[i][j] == 255){
                
                if
                (
                    (i > 0   && binaryThres[i-1][j] == 0)     ||
                    (i < 949 && binaryThres[i+1][j] == 0)     ||
                    (j > 0   && binaryThres[i][j-1] == 0)     ||
                    (j < 949 && binaryThres[i][j+1] == 0)    
                )    
                {
                    eroded[i][j] = 0;
                    erosionHappened = 1;
                }

            }
        }
    }
    */

   
   unsigned char mask = 1;
   int count = 0; 
   for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {
            eroded[i][j/8] = binaryThres[i][j/8];

            if(!(j%8)) mask = 1<<7; else mask>>=1;

            if (binaryThres[i][j/8] & mask){
                
                if
                (
                    (i > 0   &&              !(binaryThres[i-1][j/8] & mask))                                                         ||
                    (i < 949 &&              !(binaryThres[i+1][j/8] & mask))                                                         ||
                    (j > 0 	 && ((j%8     && !(binaryThres[i][j/8] & mask<<1)) || (!(j%8)     && !(binaryThres[i][(j/8)-1] & 1))))    ||
                    (j < 949 && (((j+1)%8 && !(binaryThres[i][j/8] & mask>>1)) || (!((j+1)%8) && !(binaryThres[i][(j/8)+1] & 1<<7))))   
                )    
                {
                    eroded[i][j/8] = 0;
                    erosionHappened = 1;
                    //printf("# ");
                    count++;
                }

            }
        }
    }
    
    //printf("%d\n", count);
    //printf("Erosion\n");
    return erosionHappened;
}