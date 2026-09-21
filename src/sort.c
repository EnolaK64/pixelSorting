#include "../include/sort.h"

Shs initShuffleStructFromImage(const char* path) {
    // printf("Shuffling\n");
    TraceLog(LOG_DEBUG, "shuffling");
    Image img = LoadImage(path);
    float ratio = img.height / (float)img.width;
    ImageResize(&img, 500, 500 * ratio);
    Color* colors = LoadImageColors(img);
    // int nbColors;
    TraceLog(LOG_DEBUG, "Loading palette");
    // Color* palette = LoadImagePalette(img, 128 * 128, &nbColors);
    TraceLog(LOG_DEBUG, "Init positions");
    size_t* position = malloc(sizeof(size_t) * img.height * img.width);

    if (position == NULL) {
        exit(EXIT_FAILURE);
    }

    TraceLog(LOG_DEBUG, "Loading positions");
    size_t nbPos = 0;
    for (size_t i = 0; i < (size_t)img.width * img.height; i++) {
        if (!ColorIsEqual(colors[i], colors[i - 1])) {
            nbPos++;
            position[i] = nbPos;
        } else {
            position[i] = nbPos;
        }
    }
    return (Shs){colors, position, img, .step = 0};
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
        for (size_t i = 0; i < (size_t)n; i++) {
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
            if ((size_t)step > st->stepLimit) {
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
    return NULL;
};

void drawColors(Shs* shs) {
    int sizeRect = 1;
    int width = shs->img.width;
    int height = shs->img.height;
    Color* colors = shs->colors;
    for (size_t i = 0; i < (size_t)width; i++) {
        for (size_t j = 0; j < (size_t)height; j++) {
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
    return NULL;
}

void* binary_insertion_sort(void* st) {
    Shs* shs = (Shs*)st;
    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        pthread_exit(NULL);

    for (size_t i = 1; i < n; i++) {
        size_t tempPos = pos[i];
        Color tempColor = c[i];

        // 1. Recherche dichotomique de la position d'insertion
        size_t left = 0;
        size_t right = i;

        while (left < right) {
            size_t mid = left + (right - left) / 2;

            if (tempPos >= pos[mid]) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        // 2. Décalage des éléments vers la droite pour faire de la place
        for (size_t k = i; k > left; k--) {
            pos[k] = pos[k - 1];
            c[k] = c[k - 1];
        }

        // 3. Insertion de l'élément à sa place
        pos[left] = tempPos;
        c[left] = tempColor;
    }
    return NULL;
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
    return NULL;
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

void* merge_sortThread(void* st) {
    Shs* shs = (Shs*)st;
    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2)
        pthread_exit(NULL);

    size_t mid = n / 2;

    // Appels récursifs sur la moitié gauche et la moitié droite
    merge_sortRec(pos, c, mid, &shs->step);
    merge_sortRec(pos + mid, c + mid, n - mid, &shs->step);

    // --- FUSION (MERGE) ---
    // Allocation de tampons temporaires pour la fusion
    size_t* temp_pos = (size_t*)malloc(n * sizeof(size_t));
    Color* temp_c = (Color*)malloc(n * sizeof(Color));
    if (!temp_pos || !temp_c) {
        free(temp_pos);
        free(temp_c);
        pthread_exit(NULL);
        // return;  // Sécurité en cas d'échec mémoire
    }

    size_t i = 0;    // Index pour la moitié gauche
    size_t j = mid;  // Index pour la moitié droite
    size_t k = 0;    // Index pour le tableau temporaire

    // Comparaison et fusion des deux sous-tableaux
    while (i < mid && j < n) {
        if (pos[i] <= pos[j]) {
            temp_pos[k] = pos[i];
            temp_c[k] = c[i];
            i++;
        } else {
            temp_pos[k] = pos[j];
            temp_c[k] = c[j];
            j++;
        }
        k++;
    }

    // Copie des éléments restants de la partie gauche (si existants)
    while (i < mid) {
        temp_pos[k] = pos[i];
        temp_c[k] = c[i];
        i++;
        k++;
    }

    // Copie des éléments restants de la partie droite (si existants)
    while (j < n) {
        temp_pos[k] = pos[j];
        temp_c[k] = c[j];
        j++;
        k++;
    }

    // Recopie du tableau temporaire trié vers le tableau d'origine
    for (size_t idx = 0; idx < n; idx++) {
        pos[idx] = temp_pos[idx];
        c[idx] = temp_c[idx];
    }

    // Libération de la mémoire
    free(temp_pos);
    free(temp_c);
    return NULL;
}

void merge_sortRec(size_t* pos, Color* c, size_t n, size_t* step) {
    double waitingTime = 0.00001;
    size_t stepLim = 1;
    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2)
        return;

    size_t mid = n / 2;

    // Appels récursifs sur la moitié gauche et la moitié droite
    merge_sortRec(pos, c, mid, step);
    merge_sortRec(pos + mid, c + mid, n - mid, step);

    // --- FUSION (MERGE) ---
    // Allocation de tampons temporaires pour la fusion
    size_t* temp_pos = (size_t*)malloc(n * sizeof(size_t));
    Color* temp_c = (Color*)malloc(n * sizeof(Color));
    if (!temp_pos || !temp_c) {
        free(temp_pos);
        free(temp_c);
        return;  // Sécurité en cas d'échec mémoire
    }

    size_t i = 0;    // Index pour la moitié gauche
    size_t j = mid;  // Index pour la moitié droite
    size_t k = 0;    // Index pour le tableau temporaire

    // Comparaison et fusion des deux sous-tableaux
    while (i < mid && j < n) {
        if (pos[i] <= pos[j]) {
            temp_pos[k] = pos[i];
            temp_c[k] = c[i];
            i++;
        } else {
            temp_pos[k] = pos[j];
            temp_c[k] = c[j];
            j++;
        }
        k++;
    }

    // Copie des éléments restants de la partie gauche (si existants)
    while (i < mid) {
        if (*step >= stepLim) {
            WaitTime(waitingTime);
            *step = 0;
        }
        *step += 1;
        temp_pos[k] = pos[i];
        temp_c[k] = c[i];
        i++;
        k++;
    }

    // Copie des éléments restants de la partie droite (si existants)
    while (j < n) {
        if (*step >= stepLim) {
            WaitTime(waitingTime);
            *step = 0;
        }
        *step += 1;
        temp_pos[k] = pos[j];
        temp_c[k] = c[j];
        j++;
        k++;
    }

    // Recopie du tableau temporaire trié vers le tableau d'origine
    for (size_t idx = 0; idx < n; idx++) {
        pos[idx] = temp_pos[idx];
        c[idx] = temp_c[idx];
    }

    // Libération de la mémoire
    free(temp_pos);
    free(temp_c);
}