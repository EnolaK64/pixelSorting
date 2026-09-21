#include "../include/sort.h"

Shs initShuffleStructFromImage(const char* path) {
    Image img = LoadImage(path);
    Color* colors = LoadImageColors(img);
    size_t* position = malloc(sizeof(size_t) * img.height * img.width);
    if (position == NULL) {
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < img.width * img.height; i++) {
        position[i] = i;
    }
    return (Shs){colors, position, img};
}

void deinitShuffleStruct(Shs* shs) {
    UnloadImageColors(shs->colors);
    UnloadImage(shs->img);
    free(shs->positions);
    shs->positions = NULL;
}

void shuffleColors(Shs* shs) {
    int n = shs->img.height * shs->img.width;
    Color* colors = shs->colors;
    size_t* pos = shs->positions;
    if (n > 1) {
        for (size_t i = 0; i < n; i++) {
            int j = GetRandomValue(0, n - i);
            Color tC = colors[j];
            colors[j] = colors[i];
            colors[i] = tC;

            size_t tP = pos[j];
            pos[j] = pos[i];
            pos[i] = tP;
        }
    }
}

int colorGT(Color a, Color b) {
    char hexA[8];
    char hexB[8];
    colorToHex(hexA, a);
    colorToHex(hexB, a);

    return strcmp(hexA, hexB) == 1;
}

int colorLT(Color a, Color b) {
    return a.b < b.b;
}

void bubbleSort(Shs* shs, blState* st) {
    int width = shs->img.width;
    int height = shs->img.height;
    Color* colors = shs->colors;
    size_t* pos = shs->positions;

    int step = 0;
    // size_t i = st->i;
    // size_t j = st->j;
    while (st->i >= 1) {
        while (st->j < st->i - 1) {
            step++;

            if (pos[st->j + 1] < pos[st->j]) {
                Color t = colors[st->j + 1];
                colors[st->j + 1] = colors[st->j];
                colors[st->j] = t;

                size_t tP = pos[st->j + 1];
                pos[st->j + 1] = pos[st->j];
                pos[st->j] = tP;
            }
            if (step > st->stepLimit) {
                return;
            }

            st->j++;
        }
        st->i--;
        st->j = 0;
    }
    st->storted = true;
}
void* bubbleSortThread(void* st) {
    Shs* shs = (Shs*)st;
    int width = shs->img.width;
    int height = shs->img.height;
    Color* colors = shs->colors;
    size_t* pos = shs->positions;
    int i = shs->img.width * shs->img.height, j = 0;

    while (i >= 1) {
        while (j < i - 1) {
            // step++;

            if (pos[j + 1] < pos[j]) {
                Color t = colors[j + 1];
                colors[j + 1] = colors[j];
                colors[j] = t;

                size_t tP = pos[j + 1];
                pos[j + 1] = pos[j];
                pos[j] = tP;
            }
            // if (step > stepLimit) {
            //     step = 0;
            //     // kill(getppid(), 10);
            // }

            j++;
        }
        i--;
        j = 0;
    }
};

void drawColors(Shs* shs) {
    int sizeRect = 1;
    int width = shs->img.width;
    int height = shs->img.height;
    Color* colors = shs->colors;
    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {
            DrawRectangle(i * sizeRect, j * sizeRect, sizeRect, sizeRect, colors[(j * width) + i]);
        }
    }
}

// à adapter au shs

void gnomeSort(Shs* shs, gnState* st) {
    Color* c = shs->colors;
    size_t* pos = shs->positions;
    size_t step = 0;

    while (st->i < st->n && step < st->stepLimit) {
        if (st->i == 0 || pos[st->i] >= pos[st->i - 1]) {
            st->i++;
        } else {
            // Permutation pos
            size_t tempPos = pos[st->i];
            pos[st->i] = pos[st->i - 1];
            pos[st->i - 1] = tempPos;

            // Permutation c
            Color tempColor = c[st->i];
            c[st->i] = c[st->i - 1];
            c[st->i - 1] = tempColor;

            st->i--;
        }
        step++;
    }
}

void binary_insertion_sort_step(Shs* shs, fsState* st) {
    if (st->n <= 1 || st->i >= st->n)
        return;

    size_t step = 0;
    Color* c = shs->colors;
    size_t* pos = shs->positions;

    while (st->i < st->n && step < st->stepLimit) {
        if (st->state == 0) {
            // Si l'intervalle est réduit à un seul point (left == right), on a trouvé !
            if (st->left >= st->right) {
                st->target = st->left;
                st->k = st->i;
                st->tempPos = pos[st->i];
                st->tempColor = c[st->i];
                st->state = 1;  // Passage immédiat au décalage
            } else {
                size_t mid = st->left + (st->right - st->left) / 2;

                if (pos[st->i] >= pos[mid]) {
                    st->left = mid + 1;
                } else {
                    st->right = mid;
                }
            }
        } else if (st->state == 1) {
            if (st->k > st->target) {
                pos[st->k] = pos[st->k - 1];
                c[st->k] = c[st->k - 1];
                st->k--;
            } else {
                pos[st->target] = st->tempPos;
                c[st->target] = st->tempColor;

                // Passation au prochain élément
                st->i++;
                st->left = 0;
                st->right = st->i;
                st->state = 0;
            }
        }

        step++;
    }
}

static void qs_push(qsState* st, size_t low, size_t high) {
    if (st->stackTop + 1 < QS_MAX_STACK) {
        st->stack[++st->stackTop] = (QsRange){low, high};
    }
    // sinon : pile pleine, en théorie impossible avec QS_MAX_STACK=64 pour n raisonnable
}

void quick_sort_step(Shs* shs, qsState* st) {
    if (st->n <= 1 || st->stackTop < 0)
        return;

    size_t step = 0;
    Color* c = shs->colors;
    size_t* pos = shs->positions;

    while (st->stackTop >= 0 && step < st->stepLimit) {
        if (st->state == 0) {
            QsRange r = st->stack[st->stackTop--];

            if (r.low >= r.high) {
                step++;
                continue;  // intervalle trivial, rien à faire
            }

            st->pLow = r.low;
            st->pHigh = r.high;
            st->pivotPos = pos[r.high];
            st->pivotColor = c[r.high];
            st->pi = r.low;
            st->pj = r.low;
            st->state = 1;

        } else if (st->state == 1) {
            if (st->pj < st->pHigh) {
                if (pos[st->pj] < st->pivotPos) {
                    size_t tmpPos = pos[st->pi];
                    Color tmpColor = c[st->pi];
                    pos[st->pi] = pos[st->pj];
                    c[st->pi] = c[st->pj];
                    pos[st->pj] = tmpPos;
                    c[st->pj] = tmpColor;
                    st->pi++;
                }
                st->pj++;
            } else {
                st->state = 2;
            }

        } else if (st->state == 2) {
            size_t tmpPos = pos[st->pi];
            Color tmpColor = c[st->pi];
            pos[st->pi] = pos[st->pHigh];
            c[st->pi] = c[st->pHigh];
            pos[st->pHigh] = tmpPos;
            c[st->pHigh] = tmpColor;

            if (st->pi > st->pLow) {
                qs_push(st, st->pLow, st->pi - 1);
            }
            if (st->pi + 1 < st->pHigh) {
                qs_push(st, st->pi + 1, st->pHigh);
            }

            st->state = 0;
        }

        step++;
    }
}