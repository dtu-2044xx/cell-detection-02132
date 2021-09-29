#include "binaryThres.h"
#include <stdio.h>
#include "cbmp.h"

void binaryThresF(unsigned char input_image[BMP_WIDTH][BMP_HEIGTH][BMP_CHANNELS], unsigned char binaryThres[BMP_WIDTH][(BMP_HEIGTH/8)+1]) {
    unsigned ThresCount = 0;
    for (int i=0; i<950; i++){
        for (int j=0; j<950; j++){
            if((input_image[i][j][0] + input_image[i][j][1] + input_image[i][j][2])/3 >= 90){
                binaryThres[i][j/8] |= 1 << (7 - (j%8));
                ThresCount++;
            } else{
                binaryThres[i][j/8] &= ~(1 << (7 - (j%8))); //kinda unnecessary
            }
        }
    }
    printf("%d\n", ThresCount);

    /*
    for (int i=50; i<300; i++){
        for (int j=0; j<1100; j++){
            if(j==100) {j=500; printf("\t");}
            if(j==950) {printf("\t");}
            printf("%-2c", binaryThres[j][i/8] & 1<<(7 - (i%8)) ? ' ' : '#' );
        }
        printf("\n");
    }
    printf("\n");
    */

}

