#pragma once

#include "shuffleStruct.h"

#include <curses.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#include "display.h"
#include "loading.h"
#include "raylib.h"
#include "states.h"
#include "utils.h"

typedef enum SortingAlgoritms {
#define X(name) name,
    SORTALGO
#undef X
        SORTING_ALGO_COUNT
} SortAlg;

extern const char* sortingAlgoStr[];

void shuffleColors(Shs* shs);
void moduloShuffle(Shs* shs);

int colorGT(Color a, Color b);
int colorLT(Color a, Color b);

void bubbleSort(Shs* shs, blState* st);
void* bubbleSortThread(void* st);
void* gnomeSort(void* st);
void* binaryInsertionSort(void* st);
void* radixSort(void* st);
void* selectionSort(void* st);

void* quickSortThread(void* st);
void quickSortRec(size_t* pos, Color* c, size_t n, size_t* step);

void* mergeSortThread(void* st);
void mergeSortRec(size_t* pos, Color* c, size_t n, size_t* step);
