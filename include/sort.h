#pragma once

#ifndef SORT_H
#define SORT_H

#include "raylib.h"

#include "raygui.h"

#endif

#include "shuffleStruct.h"

#include <signal.h>
// #include <curses.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "loading.h"
#include "states.h"
#include "utils.h"

#include "display.h"

typedef enum SortingAlgoritms {
#define X(name) name,
    SORTALGO
#undef X
        SORTING_ALGO_COUNT
} SortAlg;

extern const char* sortingAlgoStr[];

void shuffleColors(Shs* shs);
void customShuffle(Shs* shs);

int colorGT(Color a, Color b);
int colorLT(Color a, Color b);

void bubbleSort(Shs* shs, blState* st);
void* BubbleSortThread(void* st);
void* GnomeSortThread(void* st);
void* BinarySortThread(void* st);
void* RadixSortThread(void* st);
void* SelectionSortThread(void* st);
void* HeapSortThread(void* st);
void* ShellSortThread(void* st);
void* CocktailSortThread(void* st);
void* OddEvenSortThread(void* st);
void* CombSortThread(void* st);
void* BitonicSortThread(void* st);
void* CycleSortThread(void* st);
void* PancakeSortThread(void* st);
void* ShuffleSortThread(void* st);

void* QuickSortThread(void* st);
void quickSortRec(size_t* pos, Color* c, size_t n, size_t* step);

void* MergeSortThread(void* st);
void mergeSortRec(size_t* pos, Color* c, size_t n, size_t* step);
