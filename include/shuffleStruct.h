#include <stdlib.h>
#include "raylib.h"

typedef struct ShuffleStruct {
    Color* colors;
    Texture txr;
    size_t* positions;
    Image img;
    size_t n;
    size_t step;

} Shs;

#define SORTALGO \
    X(Bubble)    \
    X(Merge)     \
    X(Quick)     \
    X(Gnome)     \
    X(Binary)    \
    X(Selection) \
    X(Radix)     \
    X(Heap)      \
    X(Shell)     \
    X(Cocktail)  \
    X(OddEven)   \
    X(Cycle)     \
    X(Shuffle)   \
    X(Pancake)   \
    X(Comb)
