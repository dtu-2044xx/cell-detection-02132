#include "cbmp.h"

int cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS], int* x, int* y, unsigned short int* cellCount, char* isBlack);