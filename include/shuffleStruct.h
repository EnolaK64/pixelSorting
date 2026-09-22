#include <stdlib.h>
#include "raylib.h"

typedef struct ShuffleStruct {
    Color* colors;
    size_t* positions;
    Image img;
    size_t n;
    size_t step;

} Shs;

#define SORTALGO \
    X(BUBBLE)    \
    X(MERGE)     \
    X(QUICK)     \
    X(GNOME)     \
    X(BINARY)    \
    X(SELECTION) \
    X(RADIX)
