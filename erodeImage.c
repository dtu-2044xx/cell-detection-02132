#include "erodeImage.h"
#include "cbmp.h"

char erodeImage(unsigned char binaryThres[BMP_HEIGTH][BMP_WIDTH], unsigned char eroded[BMP_HEIGTH][BMP_WIDTH]) {

    char erosionHappened = 0;
    char isblack;    

    for (int i=0; i<BMP_HEIGTH; i++) {
        for (int j=0; j<BMP_WIDTH; j++) {

            isblack = 0;
            eroded[i][j] = binaryThres[i][j];

            
            if (binaryThres[i][j] == 255){
                
                if (i > 0){
                    if(binaryThres[i-1][j] == 0 ){
                        isblack = 1;
                    }
                }

                if (i < 949){
                    if(binaryThres[i+1][j] == 0 ){
                        isblack = 1;
                    }
                }

                if (j > 0){
                    if(binaryThres[i][j-1] == 0 ){
                        isblack = 1;
                    }
                }

                if (j < 949){
                    if(binaryThres[i][j+1] == 0 ){
                        isblack = 1;
                    }
                }

                if (isblack){
                    eroded[i][j] = 0;
                    erosionHappened = 1;

                }
            }

        }
    }

    return erosionHappened;

}