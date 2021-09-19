#include "binaryThres.h"
#include <stdio.h>
#include "cbmp.h"

void binaryThresF(unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS], unsigned char binaryThres[BMP_WIDTH][BMP_HEIGTH]) {
    //unsigned char test[950][120];
	unsigned char mask = 1;
	
    for (int i=0; i<950; i++){
        for(int j=0; j<120; j++){
            binaryThres[i][j] = 0;
        }
    }

	for (int y=0; y<950; y++){
		for (int x=0; x<950; x++){

			if(!(x%8)) mask = 1<<7; else mask>>=1;
			
			if((input_image[y][x][0] + input_image[y][x][1] + input_image[y][x][2])/3 > 90){
				binaryThres[y][x/8] = mask | binaryThres[y][x/8];
			}
		}
	}
    
    /*
    for (int y=0; y<120; y++){
        for(int i=0; i<1; i++){
            for (int x=0; x<950; x+=8){   

                if(binaryThres[x][y]){
                    printf("#"); 
                } else{
                    printf(" "); 
                }
                
            }
        printf("\n");
        }
    }
	*/

    /*
    for (int i=0; i<950; i++) {
        for (int j=0; j<950; j++) {
            if ((input_image[i][j][0] + input_image[i][j][1] + input_image[i][j][2])/3 <= 90) {
                binaryThres[i][j] = 0;
            } else {
                binaryThres[i][j] = 255;
            }
        }
        //printf("\n");
    }
    */
}