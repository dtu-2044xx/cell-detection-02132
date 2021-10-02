#include "cbmp.h"

void cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS], unsigned char x, unsigned char y, unsigned short int* cellCount, unsigned char isBlack, unsigned char clearFrame, unsigned char cellDetected);