#include <stdlib.h>
#include "./raylib.h"

#define QS_MAX_STACK 64

typedef struct bubbleState {
    size_t i;
    size_t j;
    size_t stepLimit;
    int n;

    int storted;
} blState;

typedef struct gnomeState {
    size_t i;
    size_t n;
    size_t stepLimit;
    int storted;
} gnState;

typedef struct {
    size_t n;
    size_t stepLimit;
    size_t i;
    size_t left;
    size_t right;
    size_t target;
    int state;

    // Nouveaux champs requis :
    size_t k;         // Index pour le décalage progressif
    size_t tempPos;   // Valeur temporaire
    Color tempColor;  // Couleur temporaire
} fsState;

typedef struct {
    size_t low, high;
} QsRange;

typedef struct {
    size_t n;
    size_t stepLimit;

    QsRange stack[QS_MAX_STACK];
    int stackTop;  // -1 = pile vide = tri terminé

    int state;  // 0 = pop/init partition, 1 = boucle partition, 2 = placement pivot

    size_t pLow, pHigh;  // intervalle en cours
    size_t pi, pj;       // indices de partition (Lomuto)

    size_t pivotPos;
    Color pivotColor;
} qsState;

blState genBlState(int n, size_t stepLimit);
gnState genGnState(int n, size_t stepLimit);
fsState genFsState(int n, size_t stepLimit);

bool isSorting(int guiState);
bool isPickingAlgo(int guiState);
bool isPickingImage(int guiState);
bool isWaitingSort(int guiState);