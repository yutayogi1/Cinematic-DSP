#######################################################################
# Homework Assignment 5, for EECS 22, Winter 2024
#
# Initial author: Tim Schmidt
#
# Makefile: Makefile for HW 5
#
#######################################################################

# Variables

# Default target
all: MovieLab


######################### Generate object files #######################
# Target for MovieLab.o

MovieLab.o: MovieLab.c Constants.h FileIO.h Movie.h DIPs.h Image.h
	gcc -Wall -std=c11 -c MovieLab.c -g -DNDEBUG -o MovieLab.o

# Target for FileIO.o

FileIO.o: FileIO.c FileIO.h Image.h
	gcc -Wall -std=c11 -c FileIO.c -g  -o FileIO.o

# Target for DIPs.o

DIPs.o: DIPs.c DIPs.h Image.h
	gcc -Wall -std=c11 -c DIPs.c -g -o DIPs.o -lm

# Target for Image.o

Image.o: Image.c Image.h
	gcc -Wall -std=c11 -c Image.c -g -o Image.o

# Target for ImageList.o

ImageList.o: ImageList.c ImageList.h Image.h
	gcc -Wall -std=c11 -c ImageList.c -g -o ImageList.o

# Target for Movie.o
Movie.o: Movie.c Movie.h ImageList.h
	gcc -Wall -std=c11 -c Movie.c -g -o Movie.o

######################### Generate the executable #####################
# Target for MovieLab

MovieLab: FileIO.o MovieLab.o Image.o ImageList.o Movie.o DIPs.o
	gcc MovieLab.o Image.o ImageList.o Movie.o DIPs.o FileIO.o -g -o MovieLab -lm

###############################  others  ##############################
# Target for clean-up


clean: 
	rm -f *.o
	find . -type f -name "*.yuv" ! -name "EngPlaza_512_288.yuv" -exec rm {} \;
	rm -f MovieLab
