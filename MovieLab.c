/*********************************************************************/
/* Homework Assignment 5, for EECS 22, Winter 2024                   */
/* MovieLab.c: source file for the main function                     */
/* Please use this template for your HW5.                            */
/*********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include <math.h>

#include "FileIO.h"
#include "DIPs.h"
#include "Movie.h"
#include "Constants.h"
#include "Image.h"

/* Load one movie frame from the input file */
YUVImage* LoadOneFrame(const char* fname, int n,
	unsigned int width, unsigned height);

/* Load the movie frames from the input file */
Movie *LoadMovie(const char *fname, int frameNum,
	unsigned int width, unsigned height);

/* Saves one movie frame to the output file */
void SaveOneFrame(YUVImage *image, const char *fname, FILE *file);

/* Save the movie frames to the output file */
int SaveMovie(const char *fname, Movie *movie);

/* Print the command-line arguments usage of the program */
void PrintUsage();

int main(int argc, char *argv[])
{
	int x = 0;
	char *fin = NULL;
	char *fout = NULL;
	char *watermark_name = NULL;
	unsigned int framenum = 0;
	unsigned int wm_width, wm_height;

	/*int *start = NULL;
	int *end = NULL;
	int *factor = NULL;
	int *watermark_file;*/

	int bw = 0;
	int hmirror = 0;
	int edge = 0;
	int watermark = 0;
	int spotlight = 0;
	int reverse = 0;
	int crop = 0;
	int fast = 0;
	
	
	Movie *LoadedMovie;
	IENTRY *tempframe;
	Image *spotfirst;
	Image *watermark_img;
	Image *spotlast;

	unsigned int width = 0;
	unsigned int height = 0;
	unsigned int start;
	unsigned int end;
	unsigned int speedup;
	
	/* the while loop to check options in the command line */
	while (x < argc) {
		/* the input file name */
		if (strcmp(argv[x], "-i") == 0) {
			if (x < argc - 1) {
				fin = argv[x + 1];
			} /*fi*/
			else {
				printf("Missing argument for the input file name!\n");
				return 5;
			} /*esle*/
			x += 2;
			continue;
		} /*fi*/

		/* the output file name */
		if (strcmp(argv[x], "-o") == 0) {
			if (x < argc - 1) {
				fout = argv[x + 1];
			} /*fi*/
			else {
				printf("Missing argument for the output file name!\n");
				return 5;
			} /*esle*/
			x += 2;
			continue;
		} /*fi*/

		/* the help option */
		if (strcmp(argv[x], "-h") == 0) {
			PrintUsage();
			return 0;
		} /*fi*/

		/*gets framenumber*/
		if (strcmp(argv[x], "-f") == 0) {
			if (x < argc - 1) {
				if (sscanf(argv[x + 1], "%u", &framenum) == 0){  // Try to parse an unsigned int
					printf("Invalid number format");
					return 5;
				}
				
			} /*fi*/

			else {
				printf("Missing argument for the output file name!\n");
				return 5;
			} /*esle*/
			x += 2;
			continue;
		}
		if (strcmp(argv[x], "-s") == 0) {
			if (x < argc - 1) {
				if (sscanf(argv[x + 1], "%ux%u", &width, &height) != 2){

					printf("Invalid number format");
					return 5;
				}
				
				
			} /*fi*/
			else {
				printf("Missing argument for the width/height\n");
				return 5;
			} /*esle*/
			x += 2;
			continue;
		}
		if (strcmp(argv[x], "-bw") == 0){
			bw = 1;
			x++;
			continue;
		}	
		if (strcmp(argv[x], "-hmirror") == 0){
                        hmirror = 1;
                        x++;
			continue;
                }
		if (strcmp(argv[x], "-edge") == 0){
                        edge = 1;
                        x++;
			continue;
                }
		if (strcmp(argv[x], "-spotlight") == 0){
                        spotlight= 1;
                        x++;
                        continue;
                }
		
		if (strcmp(argv[x], "-watermark") == 0) {
                        if (x < argc - 1) {
                                watermark = 1;
				watermark_name = argv[x + 1];
				watermark_img = LoadImage(watermark_name);
                        } /*fi*/
                        else {
                                printf("Missing argument for the watermark file name!\n");
                                return 5;
                        } /*esle*/
                        x += 2;
                        continue;
                } /*fi*/

		if (strcmp(argv[x], "-reverse") == 0){
                        reverse= 1;
                        x++;
                        continue;
                }
		if (strcmp(argv[x], "-crop") == 0) {
                        if (x < argc - 1) {
                                if (sscanf(argv[x + 1], "%u-%u", &start, &end) != 2){

                                        printf("Invalid number format");
                                        return 5;
                                }
				else
					crop = 1;
					
                        } /*fi*/
                        else {
                                printf("Missing argument for the start/end\n");
                                return 5;
                        } /*esle*/
                        x += 2;
                        continue;
                }

		if (strcmp(argv[x], "-fast") == 0) {
			if (x < argc - 1) {
				if (sscanf(argv[x + 1], "%u", &speedup) == 0){  // Try to parse an unsigned int
					printf("Invalid number format");
					return 5;
				}
				else
					fast = 1;
				
			} /*fi*/

			else {
				printf("Missing argument for the output file name!\n");
				return 5;
			} /*esle*/
			x += 2;
			continue;
		}


		
		x++;
	} /*elihw*/

	if (fin == NULL) {
		printf("Missing argument for the input file name!\n");
		PrintUsage();
		return 5;
	}

	if (fout == NULL) {
		printf("Missing argument for the output file name!\n");
		PrintUsage();
		return 5;
	}
	if (framenum == 0){
		printf("Missing argument for the frame number!\n");
		PrintUsage();
		return 5;
	}
	if (width == 0 || height == 0){
		printf("Missing argument for the dimensions!\n");
		PrintUsage();
		return 5;
	}

	LoadedMovie = LoadMovie(fin, framenum, width, height);	
	
	// Applies all image transformations in order
	
	YUV2RGBMovie(LoadedMovie);
	

	if(spotlight){
		if(framenum <= 40){
			printf("Invlaid frame number for spotlight operation. Must be at least 40!\n");
			PrintUsage();
			return 5;
		}
		for(int i = 0; i < 20; i++){
			spotfirst = CreateImage(width, height);
			spotlast = CreateImage(width, height);
			for(int x = 0; x < width; x++){
				for(int y = 0; y < height; y++){
					unsigned char r, g, b;
					r = GetPixelR(LoadedMovie->Frames->First->image, x, y);
					g = GetPixelG(LoadedMovie->Frames->First->image, x, y);
					b = GetPixelB(LoadedMovie->Frames->First->image, x, y);
					SetPixelR(spotfirst, x, y, r);
					SetPixelG(spotfirst, x, y, g);
					SetPixelB(spotfirst, x, y, b);
					
				
					r = GetPixelR(LoadedMovie->Frames->Last->image, x, y);
					g = GetPixelG(LoadedMovie->Frames->Last->image, x, y);
					b = GetPixelB(LoadedMovie->Frames->Last->image, x, y);
					SetPixelR(spotlast, x, y, r);
					SetPixelG(spotlast, x, y, g);
					SetPixelB(spotlast, x, y, b);
					
				}
			}
			PrependRGBImage(LoadedMovie->Frames, spotfirst);
			AppendRGBImage(LoadedMovie->Frames, spotlast);
			framenum += 2;
		}
	}

	
	tempframe = LoadedMovie->Frames->First;
	
	for(int i = 0; i < framenum; i++){
		
		if(bw){
			
			BlackNWhite(tempframe->image);
		}
		if(hmirror){
			HMirror(tempframe->image);
		}
		if(edge){
			Edge(tempframe->image);
		}
		
		/*if(crop){
			CropImageList
		}*/
		if(watermark){
			if((i % 15) == 0){
				wm_width = rand() % width;
				wm_height = rand() % height;
			}
			Watermark(tempframe->image, watermark_img, wm_width, wm_height);
		}
		if(spotlight){
			double maxrad;
			maxrad = (width/2)*(width/2) + (height/2)*(height/2);
			maxrad = sqrt(maxrad);
			if(i < 20){
				maxrad = (double)maxrad/20;
				maxrad = maxrad * i;
				Spotlight(tempframe->image, width/2, height/2, maxrad);
			}
			if(i > (framenum - 20 + 1)){
				maxrad = (double)maxrad/20;
				maxrad = -(i - framenum + 1)*maxrad;
				Spotlight(tempframe->image, width/2, height/2, maxrad);
			}
		}	
			
		
		tempframe = tempframe->Next;
	}
	if (bw)
		printf("Operation Black and White is done!\n");
	if (hmirror)
		printf("Operation Hmirror is done!\n");
	if (edge)
		printf("Operation Edge is done!\n");	
	if (spotlight)
		printf("Operation Spotlight is done!\n");
	
	if(reverse){
		ReverseImageList(LoadedMovie->Frames);
		printf("Operation Reverse is done!\n");
	}
	if(crop){
		CropImageList(LoadedMovie->Frames, start, end);
		printf("Operation Crop is done! New number of frames is %u.\n", LoadedMovie->Frames->Length);
	}	
	if(fast){
		printf("Operation Fast is done! New number of frames is %u.\n", LoadedMovie->Frames->Length);
		FastImageList(LoadedMovie->Frames, speedup);
	}
		
	RGB2YUVMovie(LoadedMovie);
	SaveMovie(fout, LoadedMovie);
	
	
	
	
	DeleteImage(watermark_img);
	fin = NULL;
	fout = NULL;
	DeleteMovie(LoadedMovie);
	return 0;
}

void PrintUsage()
{
	printf("\nUsage: MovieLab -i <file> -o <file> -f <framenum> [options]\n"
	       "Options:\n"
	       "-s <WidthxHeight>     To set the resolution of the input stream (WidthxHeight)\n"
	       "-bw                   Activate the black and white filter on every movie frame\n"
	       "-hmirror              Activate horizontal mirror on every movie frame\n"
	       "-edge                 Activate the edge filter on every movie frame\n"
	       "-crop <start-end>     Crop the movie frames from <start> to <end>\n"
	       "-fast <factor>        Fast forward the movie by <factor>\n"
	       "-reverse              Reverse the frame order of the input movie\n"
	       "-watermark <file>     Add a watermark from <file> to every movie frame\n"
	       "-spotlight            Spotlight the fade in and fade out\n"
	       "-rotate               Rotate and zoom in/out the input movie\n"
	       "-h                    Display this usage information\n"
	      );
}

/* Load one movie frame from the input file */
YUVImage* LoadOneFrame(const char* fname, int n,
	unsigned int width, unsigned height)
{
	FILE *file;
	unsigned int x, y;
	unsigned char c;
	YUVImage* YUVimage;

	/* Check errors */
	assert(fname);
	assert(n >= 0);

	YUVimage = CreateYUVImage(width, height);
	if (YUVimage == NULL) {
		return NULL;
	}

	/* Open the input file */
	file = fopen(fname, "r");
	if (file == NULL) {
		DeleteYUVImage(YUVimage);
		return NULL;
	}

	/* Find the desired frame */
	fseek(file, 1.5 * n * width * height, SEEK_SET);

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			c = fgetc(file);
			SetPixelY(YUVimage, x, y, c);
		} /*rof*/
	}

	for (y = 0; y < height; y += 2) {
		for (x = 0; x < width; x += 2) {
			c = fgetc(file);
			SetPixelU(YUVimage, x, y, c);
			SetPixelU(YUVimage, x + 1, y, c);
			SetPixelU(YUVimage, x, y + 1, c);
			SetPixelU(YUVimage, x + 1, y + 1, c);
		}
	}

	for (y = 0; y < height; y += 2) {
		for (x = 0; x < width; x += 2) {
			c = fgetc(file);
			SetPixelV(YUVimage, x, y, c);
			SetPixelV(YUVimage, x + 1, y, c);
			SetPixelV(YUVimage, x, y + 1, c);
			SetPixelV(YUVimage, x + 1, y + 1, c);
		}
	}

	/* Check errors */
	assert(ferror(file) == 0);

	/* Close the input file and return */
	fclose(file);
	file = NULL;
	return YUVimage;
}

/* Load the movie frames from the input file */
Movie *LoadMovie(const char *fname, int frameNum,
	unsigned int width, unsigned height)
{
	Movie *movie;
	ILIST *list;
	YUVImage *image;
	list = CreateImageList();
	movie = CreateMovie();
	
	for(int i = 0; i < frameNum; i++){
		image = LoadOneFrame(fname, i, width, height);
		AppendYUVImage(list, image);
	}
	movie->Frames = list;
	return movie;
}

/* Save the movie frames to the output file */
int SaveMovie(const char *fname, Movie *movie)
{
	int count;
	FILE *file;
	IENTRY *curr;

	/* Open the output file */
	file = fopen(fname, "w");
	if (file == NULL) {
		return 1;
	}

	count = 0;
	curr = movie->Frames->First;
	while (curr != NULL) {

		SaveOneFrame(curr->image, fname, file);
		curr = curr->Next;
		count++;
	}

	fclose(file);
	file = NULL;

	printf("The movie file %s has been written successfully!\n", fname);
	printf("%d frames are written to the file %s in total.\n", count, fname);
	return 0;
}

/* Saves one movie frame to the output file */
void SaveOneFrame(YUVImage *image, const char *fname, FILE *file)
{
	int x, y;
	for (y = 0; y < image->H; y++) {
		for (x = 0; x < image->W; x++) {
			fputc(GetPixelY(image, x, y), file);
		}
	}

	for (y = 0; y < image->H; y += 2) {
		for (x = 0; x < image->W; x += 2) {
			fputc(GetPixelU(image, x, y), file);
		}
	}

	for (y = 0; y < image->H; y += 2) {
		for (x = 0; x < image->W; x += 2) {
			fputc(GetPixelV(image, x, y), file);
		}
	}
}

/* EOF */
