#pragma once

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/raylib.h"
#include "../include/states.h"
#include "utils.h"

#define SORTALGO \
    X(BUBBLE)    \
    X(MERGE)     \
    X(QUICK)     \
    X(GNOME)     \
    X(BINARY)

typedef struct ShuffleStruct {
    Color* colors;
    size_t* positions;
    Image img;
    size_t step;

} Shs;

typedef enum SortingAlgoritms {
#define X(name) name,
    SORTALGO
#undef X
        SORTING_ALGO_COUNT
} SortAlg;

// 2. Génération du tableau de chaînes (char *)
static const char* sortingAlgoStr[] = {
#define X(name) #name,
    SORTALGO
#undef X
};

Shs initShuffleStructFromImage(const char*);
void deinitShuffleStruct(Shs* st);
// void shuffleColors(Color* colors, size_t n);
void shuffleColors(Shs* shs);

int colorGT(Color a, Color b);
int colorLT(Color a, Color b);

void bubbleSort(Shs* shs, blState* st);
void* bubbleSortThread(void* st);
void* gnomeSort(void* st);
void* binary_insertion_sort(void* st);
void* quick_sortThread(void* st);
void quick_sortRec(size_t* pos, Color* c, size_t n, size_t* step);

void* merge_sortThread(void* st);
void merge_sortRec(size_t* pos, Color* c, size_t n, size_t* step);

void drawColors(Shs* shs);