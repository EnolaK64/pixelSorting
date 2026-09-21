#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/raylib.h"
#include "../include/states.h"
#include "utils.h"
#include <pthread.h>
typedef struct ShuffleStruct {
    Color* colors;
    size_t* positions;
    Image img;
    size_t step;

} Shs;



Shs initShuffleStructFromImage(const char*);
void deinitShuffleStruct(Shs *st);
// void shuffleColors(Color* colors, size_t n);
void shuffleColors(Shs* shs);

int colorGT(Color a, Color b);
int colorLT(Color a, Color b);

void bubbleSort(Shs *shs, blState* st);
void* bubbleSortThread(void* st);
void *gnomeSort(void* st);
void binary_insertion_sort_step(Shs *shs, fsState* st);
void* quick_sortThread(void* st);
void quick_sortRec(size_t* pos, Color* c, size_t n, size_t *step);

void drawColors(Shs* shs);