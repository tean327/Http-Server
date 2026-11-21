#ifndef FILE_LOADER_H_
#define FILE_LOADER_H_
#include <stdio.h>

typedef struct
{
    unsigned char r, g, b;
} Pixel;

typedef struct
{
    unsigned char header[54];
    int dataPos;
    int fileSize;
    int width;
    int height;
    int maxValue;
    unsigned char *data;
} Image;

Image *loadBMP(char *pFilename);

#endif