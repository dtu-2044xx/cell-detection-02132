#include "cbmp.h"

void cellDetection(unsigned char erodedImage[BMP_HEIGTH][BMP_WIDTH], unsigned char OGImage[BMP_HEIGTH][BMP_WIDTH][BMP_CHANNELS], char x, char y, unsigned short int* cellCount, char isBlack, char clearFrame, char cellDetected);