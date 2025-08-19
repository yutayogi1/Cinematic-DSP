/*********************************************************************/
/* Homework Assignment 5, for EECS 22, Winter 2024                   */
/* DIPs.c: source file for DIP operations                            */
/*********************************************************************/

#include <stdlib.h>
#include <assert.h>
#include "DIPs.h"
#include "Constants.h"
#include "string.h"
#include "math.h"

/* Black and White */
Image *BlackNWhite(Image *image)
{
	assert(image);
	int x, y, tmp;

	for (y = 0; y < ImageHeight(image); y++) {
		for (x = 0; x < ImageWidth(image); x++) {
		tmp = (GetPixelR(image, x, y) + GetPixelG(image, x, y) + GetPixelB(image, x, y)) / 3;
			SetPixelR(image, x, y, tmp);
			SetPixelG(image, x, y, tmp);
		SetPixelB(image, x, y, tmp);
		}
	}
	return image;
}

/* Mirror image horizontal  */
Image *HMirror(Image *image) {
	assert(image);
	int x, y;
	for (y = 0; y < ImageHeight(image); y++) {
		for (x = 0; x < ImageWidth(image)/2; x++) {
			SetPixelG(image, ImageWidth(image) - 1 - x, y, GetPixelG(image, x, y));
			SetPixelB(image, ImageWidth(image) - 1 - x, y, GetPixelB(image, x, y));
			SetPixelR(image, ImageWidth(image) - 1 - x, y, GetPixelR(image, x, y));
		}
	}
	return image;
}

/* Edge detection */
Image *Edge(Image *image) {
	assert(image);
	Image *tmpImage = CreateImage(ImageWidth(image), ImageHeight(image));
	assert(tmpImage);

	int x, y, m, n;
	memcpy(tmpImage->R, image->R, ImageWidth(image) * ImageHeight(image) * sizeof(unsigned char));
	memcpy(tmpImage->G, image->G, ImageWidth(image) * ImageHeight(image) * sizeof(unsigned char));
	memcpy(tmpImage->B, image->B, ImageWidth(image) * ImageHeight(image) * sizeof(unsigned char));
	for (y = 1; y < ImageHeight(image) - 1; y++) {
		for (x = 1; x < ImageWidth(image) - 1; x++) {
			int tmpR = 0;
			int tmpG = 0;
			int tmpB = 0;
			for (m = -1; m <= 1; m++) {
				for (n = -1; n <= 1; n++) {
					tmpR += (GetPixelR(tmpImage, x, y) - GetPixelR(tmpImage, x + n, y + m));
					tmpG += (GetPixelG(tmpImage, x, y) - GetPixelG(tmpImage, x + n, y + m));
					tmpB += (GetPixelB(tmpImage, x, y) - GetPixelB(tmpImage, x + n, y + m));
				}
			}
			SetPixelR(image, x, y, (tmpR > 255) ? 255 : (tmpR < 0) ? 0 : tmpR);
			SetPixelG(image, x, y, (tmpG > 255) ? 255 : (tmpG < 0) ? 0 : tmpG);
			SetPixelB(image, x, y, (tmpB > 255) ? 255 : (tmpB < 0) ? 0 : tmpB);
		}
	}
	for (y = 0; y < ImageHeight(image); y++) {
		x = 0;
		SetPixelR(image, x, y, 0);
		SetPixelG(image, x, y, 0);
		SetPixelB(image, x, y, 0);
		x = ImageWidth(image) - 1;
		SetPixelR(image, x, y, 0);
		SetPixelG(image, x, y, 0);
		SetPixelB(image, x, y, 0);
	}
	for (x = 0; x < ImageWidth(image); x++) {
		y = 0;
		SetPixelR(image, x, y, 0);
		SetPixelG(image, x, y, 0);
		SetPixelB(image, x, y, 0);
		y = ImageHeight(image) - 1;
		SetPixelR(image, x, y, 0);
		SetPixelG(image, x, y, 0);
		SetPixelB(image, x, y, 0);
	}
	DeleteImage(tmpImage);
	tmpImage = NULL;
	return image;
}



/* Add a watermark to an image */
Image *Watermark(Image *image, const Image *watermark, unsigned int topLeftX, unsigned int topLeftY)
{
	unsigned int adjustedRed, adjustedGreen, adjustedBlue;
	int watermarkX, watermarkY;

	// Iterate over each pixel in the image
	for (int i = 0; i < image->W; i++) {
		for (int j = 0; j < image->H; j++) {
			// Calculate the corresponding position in the watermark
			// Use modulo to handle wrapping around the watermark
			watermarkX = (i + topLeftX) % watermark->W;
			watermarkY = (j + topLeftY) % watermark->H;

			// Check if the watermark pixel is black (RGB = 0, 0, 0)
			if ((0 == GetPixelR(watermark, watermarkX, watermarkY)) &&
   			(0 == GetPixelG(watermark, watermarkX, watermarkY)) &&
   			(0 == GetPixelB(watermark, watermarkX, watermarkY))) {

   				// Brighten the image pixel by 45%
   				adjustedRed = 1.45 * GetPixelR(image, i, j);
   				adjustedGreen = 1.45 * GetPixelG(image, i, j);
   				adjustedBlue = 1.45 * GetPixelB(image, i, j);

   				// Clamp pixel values to the maximum of 255
   				if (adjustedRed > 255)
	  				 adjustedRed = 255;
   				if (adjustedGreen > 255)
	   				adjustedGreen = 255;
   				if (adjustedBlue > 255)
	   				adjustedBlue = 255;

   				// Update the image pixel with the adjusted values
   				SetPixelR(image, i, j, (unsigned char)adjustedRed);
   				SetPixelG(image, i, j, (unsigned char)adjustedGreen);
   				SetPixelB(image, i, j, (unsigned char)adjustedBlue);
			}
		}
	}

	return image;
}

/* Apply a spotlight effect to an image */
Image *Spotlight(Image *image, int centerX, int centerY, unsigned int radius)
{
    int deltaX, deltaY;
    int squaredDistance;
    double distance;

    // Iterate over each pixel in the image
    for (int i = 0; i < image->W; i++) {
        for (int j = 0; j < image->H; j++) {
            // Calculate the squared distance from the current pixel to the spotlight center
            deltaX = (i - centerX);
            deltaY = (j - centerY);
            squaredDistance = deltaX * deltaX + deltaY * deltaY;
            distance = sqrt(squaredDistance);

            // If the pixel is outside the spotlight radius, set it to black
            if (distance > radius) {
                SetPixelR(image, i, j, 0);
                SetPixelG(image, i, j, 0);
                SetPixelB(image, i, j, 0);
            }
        }
    }

    return image;
}


/* Rotate and zoom an image */
Image *Rotate(Image *image, double Angle, double ScaleFactor)
{
	/* to be implemented */
	return image;

}
/* EOF */
