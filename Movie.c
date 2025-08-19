/*********************************************************************/
/* Homework Assignment 5, for EECS 22, Winter 2024                   */
/* Movie.c: source file for basic movie manipulations                */
/*********************************************************************/

#include <stdlib.h>
#include <assert.h>
#include "Movie.h"



int clip(int x){
	if(x > 255)
		x = 255;
	if (x < 0)
		x = 0;
	return x;
}

/* Allocate the memory space for the movie and the memory space */
/* for the frame list. Return the pointer to the movie. */
Movie *CreateMovie(void)
{
	Movie *movieptr;
	movieptr = (Movie*) malloc(sizeof(Movie));
	//movieptr->Frames = malloc(sizeof(ILIST));
	
	return movieptr;
}

/* Release the memory space for the frame list. */
/* Release the memory space for the movie. */
void DeleteMovie(Movie *movie)
{
	DeleteImageList(movie->Frames);
	
	free(movie);
	movie = NULL;

}

/* Convert a YUV movie to a RGB movie */
void YUV2RGBMovie(Movie *movie)
{
	// Change all values from YUV to RGB
	IENTRY *temp = movie->Frames->First;
	
	int RY, GU, BV;
	int C, D, E;
	for(int i = 0; i < (movie->Frames->Length); i++){
		if(temp == NULL)
			break;
		Image *newimage;
		newimage = CreateImage(ImageWidth(temp->image),ImageHeight(temp->image));
		for(int x = 0; x < (ImageWidth(temp->image)); x++){
			for(int y = 0; y < (ImageHeight(temp->image)); y++){
				
				

				RY = GetPixelY(temp->image, x, y);
				GU = GetPixelU(temp->image, x, y);
				BV = GetPixelV(temp->image, x, y);
				
				C = RY - 16;
				D = GU - 128;
				E = BV - 128;

				RY = clip((298*C + 409*E + 128) >> 8);
				GU = clip((298*C - 100*D - 208*E + 128) >> 8);
				BV = clip((298*C + 516*D + 128) >> 8);
			
				SetPixelR(newimage, x, y, (unsigned char)RY);
				SetPixelG(newimage, x, y, (unsigned char)GU);
				SetPixelB(newimage, x, y, (unsigned char)BV);

			}
		} // End loop one image
		DeleteYUVImage(temp->image);
		temp->image = newimage;
		temp = temp->Next; //Go to next image, leave loop when done with linked list
		
	}
}

/* Convert a RGB movie to a YUV movie */
void RGB2YUVMovie(Movie *movie)
{
	// Change all values from YUV to RGB
	IENTRY *temp;
	temp = movie->Frames->First;
	unsigned int width, height;
	int R, G, B, Y, U, V;
	width = ImageWidth(temp->image);
	height = ImageHeight(temp->image);
	for(int i = 0; i < (movie->Frames->Length); i++){
		if(temp == NULL)
			break;
		YUVImage *newimage;
		newimage = CreateYUVImage(width, height);
		for(int x = 0; x < width; x++){
			for(int y = 0; y < height; y++){
				
				

				R = GetPixelR(temp->image, x, y);
				G = GetPixelG(temp->image, x, y);
				B = GetPixelB(temp->image, x, y);
				
				

				Y = clip(((66*R + 129*G + 25*B + 128) >> 8) + 16);
				U = clip(((-38*R - 74*G + 112*B + 128) >> 8) + 128);
				V = clip(((112*R + -94*G + -18*B + 128) >> 8) + 128);
			
				SetPixelY(newimage, x, y, (unsigned char)Y);
				SetPixelU(newimage, x, y, (unsigned char)U);
				SetPixelV(newimage, x, y, (unsigned char)V);

			}
		} // End loop one image
		DeleteImage(temp->image);
		temp->image = newimage;
		temp = temp->Next; //Go to next image, leave loop when done with linked list
		
	}
	
}

/* EOF */
