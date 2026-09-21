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

void* gnomeSort(void* st) {
    size_t i = 0;

    Shs* shs = (Shs*)st;
    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    while (i < n) {
        // Si on est au début du tableau ou que les éléments sont dans le bon ordre
        if (i == 0 || pos[i] >= pos[i - 1]) {
            i++;
        } else {
            // Échange des positions
            size_t tempPos = pos[i];
            pos[i] = pos[i - 1];
            pos[i - 1] = tempPos;

            // Échange des couleurs associées
            Color tempColor = c[i];
            c[i] = c[i - 1];
            c[i - 1] = tempColor;

            // On recule d'un cran pour vérifier l'élément permuté
            i--;
        }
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

void* quick_sortThread(void* st) {
    Shs* shs = (Shs*)st;
    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2) {
        pthread_exit(NULL);
    }

    // Choix du pivot (dernier élément)
    size_t pivot_pos = pos[n - 1];
    Color pivot_color = c[n - 1];

    size_t i = 0;  // Index de la frontière des éléments plus petits que le pivot

    // Partitionnement
    for (size_t j = 0; j < n - 1; j++) {
        if (pos[j] <= pivot_pos) {
            // Swap pos
            size_t tempPos = pos[i];
            pos[i] = pos[j];
            pos[j] = tempPos;

            // Swap c
            Color tempColor = c[i];
            c[i] = c[j];
            c[j] = tempColor;

            i++;
        }
    }

    // Placement final du pivot à sa position exacte (index i)
    pos[n - 1] = pos[i];
    pos[i] = pivot_pos;

    c[n - 1] = c[i];
    c[i] = pivot_color;

    // Appels récursifs par arithmétique de pointeurs
    quick_sortRec(pos, c, i, &shs->step);                          // Sous-tableau de gauche (0 à i-1)
    quick_sortRec(pos + i + 1, c + i + 1, n - i - 1, &shs->step);  // Sous-tableau de droite (i+1 à n-1)
}

void quick_sortRec(size_t* pos, Color* c, size_t n, size_t* step) {
    // WaitTime(0.001);
    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2)
        return;

    // Choix du pivot (dernier élément)
    size_t pivot_pos = pos[n - 1];
    Color pivot_color = c[n - 1];

    size_t i = 0;  // Index de la frontière des éléments plus petits que le pivot

    // Partitionnement
    for (size_t j = 0; j < n - 1; j++) {
        if (pos[j] <= pivot_pos) {
            // Swap pos
            size_t tempPos = pos[i];
            pos[i] = pos[j];
            pos[j] = tempPos;

            // Swap c
            Color tempColor = c[i];
            c[i] = c[j];
            c[j] = tempColor;

            i++;
            if (*step == 20) {
                WaitTime(0.0000001);
                *step = 0;
            }
            *step += 1;
        }
    }

    // Placement final du pivot à sa position exacte (index i)
    pos[n - 1] = pos[i];
    pos[i] = pivot_pos;

    c[n - 1] = c[i];
    c[i] = pivot_color;

    // Appels récursifs par arithmétique de pointeurs
    quick_sortRec(pos, c, i, step);                          // Sous-tableau de gauche (0 à i-1)
    quick_sortRec(pos + i + 1, c + i + 1, n - i - 1, step);  // Sous-tableau de droite (i+1 à n-1)
}