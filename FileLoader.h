#ifndef FILE_LOADER_H_
#define FILE_LOADER_H_
#include <stdio.h>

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

typedef struct 
{
    int fileSize;
    unsigned char *data;
} TextFile;

Image *loadBMP(char *pFilename);
TextFile *loadTextFile(char *pFilename);
void emptyFile(char *pFilename);

#endif