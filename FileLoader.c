#include"FileLoader.h"
#include <stdlib.h>

/// @brief This function is used to load a .bmp file from a file path passed in param
/// @param pFilename The filePath
/// @return The img in a struct that stores all needed information of it
Image *loadBMP(char *pFilename)
{
    Image *bmp = (Image *)malloc(sizeof(Image));
    if (!bmp)
    {
        printf("Could not allocate memory for BMP\n");
        return NULL;
    }

    FILE *file = fopen(pFilename, "rb");
    if (!file)
    {
        printf("Image could not be opened\n");
        free(bmp);
        return NULL;
    }

    // On vérifie si la taille du header est bien 54
    if (fread(bmp->header, 1, 54, file) != 54)
    {
        printf("Not a correct BMP file\n");
        free(bmp);
        fclose(file);
        return NULL;
    }
    // Un fichier BMP commencera toujours par les lettres b et m donc on check
    if (bmp->header[0] != 'B' || bmp->header[1] != 'M')
    {
        printf("Not a correct BMP file\n");
        free(bmp);
        fclose(file);
        return NULL;
    }

    bmp->dataPos = *(int *)&(bmp->header[0x0A]);
    bmp->fileSize = *(int *)&(bmp->header[0x22]);
    bmp->width = *(int *)&(bmp->header[0x12]);
    bmp->height = *(int *)&(bmp->header[0x16]);

    if (bmp->fileSize == 0)
        bmp->fileSize = bmp->width * bmp->height * 3; // 3 : one byte for each Red, Green and Blue component
    if (bmp->dataPos == 0)
        bmp->dataPos = 54; // The BMP header is done that way

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file); //go to the beginning of the file 

    bmp->data = malloc(sizeof(char) * fileSize);
    if (!bmp->data)
    {
        printf("Could not allocate memory for BMP data\n");
        free(bmp);
        fclose(file);
        return NULL;
    }

    // Read the actual data from the file into the buffer
    fread(bmp->data, 1, fileSize, file);

    bmp->fileSize = fileSize;

    // Everything is in memory now, the file can be closed
    fclose(file);

    return bmp;
}


/// @brief Used to load a generic file that could be binary or text based. The file path is passed as parameter of this function
/// @param pFilename The filePath
/// @return A struct that contains the fileData but also the size in octets of this file
GenericFile *loadGenericFile(char *pFilename)
{
    GenericFile *gF = (GenericFile *)malloc(sizeof(GenericFile));
    if (!gF)
    {
        printf("Could not allocate memory for text file\n");
        return NULL;
    }

    FILE *file = fopen(pFilename, "r");
    if (!file)
    {
        printf("File could not be opened\n");
        free(gF);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    gF->fileSize = ftell(file);
    rewind(file); //go to the beginning of the file 

    gF->data = malloc(sizeof(char) * gF->fileSize);
    if (!gF->data)
    {
        printf("Could not allocate memory for text file data\n");
        free(gF);
        fclose(file);
        return NULL;
    }


    fread(gF->data, 1, gF->fileSize, file);

    fclose(file);
    return gF;
}

/// @brief Used to empty a file stored on the serveur 
/// @param pFilename the filePath
void emptyFile(char *pFilename)
{
    FILE* file = fopen(pFilename, "w");
    if(!file)
        printf("Could not open file: %s\n", pFilename); 
    else 
    {   
        rewind(file); //go to the beginning of the file 
        fclose(file);
    }
}