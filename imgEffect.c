#include"imgEffect.h"

void BlurBMP(Image *image, int nbPixels)
{
    if (nbPixels > 0)
    {
        int i, j, rowSize = ((image->width * 3 + 3) / 4) * 4;
        for ( i = 0; i < image->height; i += nbPixels)
        {
            for ( j = 0; j < image->width; j += nbPixels)
            {
                int AverageRed = 0;
                int AverageGreen = 0;
                int AverageBlue = 0;
                int count = 0;
                for (int x = i; x < i + nbPixels; x++)
                {
                    for (int y = j; y < j + nbPixels; y++)
                    {
                        if (x < image->height && y < image->width)
                        {
                            int ind = image->dataPos+x*rowSize + y*3;
                            AverageRed += image->data[ind];
                            AverageGreen += image->data[ind+1];
                            AverageBlue += image->data[ind+2];
                            count++;
                        }
                    }
                }
                AverageRed /= count;
                AverageGreen /= count;
                AverageBlue /= count;

                for (int x = i; x < i + nbPixels; x++)
                {
                    for (int y = j; y < j + nbPixels; y++)
                    {
                        if (x < image->height && y < image->width)
                        {
                            int ind = image->dataPos+x*rowSize + y*3;
                            image->data[ind] = AverageRed;
                            image->data[ind+1] = AverageGreen;
                            image->data[ind+2] = AverageBlue;
                        }
                    }
                }
            }
        }
    }
}