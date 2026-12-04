#include"FileLoader.h"
#include <stdlib.h>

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

TextFile *loadTextFile(char *pFilename)
{
    TextFile *txt = (TextFile *)malloc(sizeof(TextFile));
    if (!txt)
    {
        printf("Could not allocate memory for text file\n");
        return NULL;
    }

    FILE *file = fopen(pFilename, "r");
    if (!file)
    {
        printf("File could not be opened\n");
        free(txt);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    txt->fileSize = ftell(file);
    rewind(file); //go to the beginning of the file 

    txt->data = malloc(sizeof(char) * txt->fileSize);
    if (!txt->data)
    {
        printf("Could not allocate memory for text file data\n");
        free(txt);
        fclose(file);
        return NULL;
    }


    fread(txt->data, 1, txt->fileSize, file);

    fclose(file);
    return txt;
}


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