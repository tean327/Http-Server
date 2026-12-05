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
} GenericFile;

/// @brief This function is used to load a .bmp file from a file path passed in param
/// @param pFilename The filePath
/// @return The img in a struct that stores all needed information of it
Image *loadBMP(char *pFilename);

/// @brief Used to load a generic file that could be binary or text based. The file path is passed as parameter of this function
/// @param pFilename The filePath
/// @return A struct that contains the fileData but also the size in octets of this file
GenericFile *loadGenericFile(char *pFilename);

/// @brief Used to empty a file stored on the serveur 
/// @param pFilename the filePath
void emptyFile(char *pFilename);

#endif