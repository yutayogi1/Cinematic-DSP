/*********************************************************************/
/* Homework Assignment 5, for EECS 22, Winter 2024                   */
/* ImageList.c: source file for image list manipulations             */
/*********************************************************************/

#include <stdlib.h>
#include <assert.h>
#include "ImageList.h"
#include <stdio.h>

/* Create a new image list */
ILIST *CreateImageList(void)
{
	ILIST *imglist = (ILIST*)malloc(sizeof(ILIST));

	imglist->Length = 0;
	imglist->First = NULL;
	imglist->Last = NULL;
	
	return imglist;
}

/* Delete an image list (and all entries) */
void DeleteImageList(ILIST *list)
{
	IENTRY *temp = list->First;
	IENTRY *next;
	while(temp != NULL){
		DeleteYUVImage(temp->image);
		next = temp->Next;
		free(temp);
		temp = next;
	}
	if(temp)
		free(temp);
	if(next)
		free(next);
	temp = NULL;
	next = NULL;
	list->First = NULL;
	list->Last = NULL;
	free(list);
	list = NULL;
}

/* Insert a RGB image to the image list at the end */
void AppendRGBImage(ILIST *list, Image *RGBimage)
{
	IENTRY *entry = (IENTRY*)malloc(sizeof(IENTRY));
	entry->image = RGBimage;
	entry->List = list;
	
	if(list->Length > 0) //When there are already elements in teh list
	{
		
		entry->Prev = list->Last; 
		list->Last->Next = entry; 
		entry->Next = NULL; 
		list->Last = entry;
	}
	else	//Case for first image
	{
		entry->Prev = NULL; 
		entry->Next = NULL; 
		list->First = entry; 
	}
		list->Length++;

}

/* Insert a YUV image to the image list at the end */
void AppendYUVImage(ILIST *list, YUVImage *YUVimage)
{
	IENTRY *entry = (IENTRY*)malloc(sizeof(IENTRY));
	entry->image = YUVimage;
	entry->List = list;
	
	if(list->Length > 0)
	{
		
		entry->Prev = list->Last; 
		list->Last->Next = entry; 
		entry->Next = NULL; 
		list->Last = entry;
	}
	else
	{
		entry->Prev = NULL; 
		entry->Next = NULL; 
		list->First = entry; 
		list->Last = entry;
	}
		list->Length++;

}

/* Crop an image list */
void CropImageList(ILIST *list, unsigned int start, unsigned int end)
{
    IENTRY *newFirst, *newLast;
    newFirst = list->First;
    newLast = list->Last;

    for (int i = 0; i < start; i++) 
	{
        newFirst = newFirst->Next;
        DeleteImage(newFirst->Prev->image);
        free(newFirst->Prev);
    }

    for (int i = 0; i < (list->Length - end - 1); i++) 
	{
        newLast = newLast->Prev;
        DeleteImage(newLast->Next->image);
        free(newLast->Next);
    }

    list->First = newFirst;
    list->Last = newLast;
    newFirst->Prev = NULL;
    newLast->Next = NULL;
    list->Length = (end - start + 1);
}

/* Fast forward an image list */
void FastImageList(ILIST *list, unsigned int factor)
{
    IENTRY *current = list->First;
    IENTRY *previous = NULL;
    IENTRY *nextEntry = NULL;
    IENTRY *toDelete = NULL;
    unsigned int count = 0;

    while (current) {
        nextEntry = current;
        for (int j = 0; (j < factor) && (current != NULL); j++) {
            if (j == 0) {
                current = current->Next;
            } else {
                toDelete = current;
                current = current->Next;
                DeleteImage(toDelete->image);
                free(toDelete);
            }
            count += 1;
        }

        if (previous != NULL)
            previous->Next = nextEntry;

        nextEntry->Next = current;
        nextEntry->Prev = previous;
        previous = nextEntry;
    }

    list->Last = previous;
    list->Last->Next = NULL;
    list->Length = count;
}

/* Reverse an image list */
void ReverseImageList(ILIST *list)
{
    IENTRY *temp;
    IENTRY *current;
    IENTRY *nextEntry;

    if (list == NULL || list->First == NULL)
        return;

    temp = list->First;
    list->First = list->Last;
    list->Last = temp;

    nextEntry = list->First;

    for (int i = 0; i < list->Length; i++) {
        current = nextEntry;
        temp = current->Next;
        current->Next = current->Prev;
        current->Prev = temp;
        nextEntry = current->Next;
    }
}

/* Insert a RGB image to the image list in the front */
void PrependRGBImage(ILIST *list, Image *RGBimage)
{
    IENTRY *entry = (IENTRY *)malloc(sizeof(IENTRY));
    entry->image = RGBimage;
    entry->List = list;

    if (list->Length > 0) {
        entry->Next = list->First;
        list->First->Prev = entry;
        entry->Prev = NULL;
        list->First = entry;
    } else {
        entry->Prev = NULL;
        entry->Next = NULL;
        list->First = entry;
        list->Last = entry;
    }
    list->Length++;
}

/* EOF */
