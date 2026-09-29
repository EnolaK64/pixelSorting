#include "../include/sort.h"

const char* sortingAlgoStr[] = {
#define X(name) #name,
    SORTALGO
#undef X
    "Quit"};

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

void customShuffle(Shs* shs) {
    size_t* pos = shs->positions;
    size_t n = shs->img.height * shs->img.width;
    for (size_t i = 0; i < n; i++) {
        // if (i % 2) {
        //     pos[i] = i - i;
        // } else {
        //     pos[i] = i + i;
        // }

        pos[i] = n - i;
    }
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
void* BubbleSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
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

// à adapter au shs

void* GnomeSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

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

void* BinarySortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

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

void* QuickSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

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
    quickSortRec(pos, c, i, &shs->step);                          // Sous-tableau de gauche (0 à i-1)
    quickSortRec(pos + i + 1, c + i + 1, n - i - 1, &shs->step);  // Sous-tableau de droite (i+1 à n-1)
    return NULL;
}

void quickSortRec(size_t* pos, Color* c, size_t n, size_t* step) {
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
    quickSortRec(pos, c, i, step);                          // Sous-tableau de gauche (0 à i-1)
    quickSortRec(pos + i + 1, c + i + 1, n - i - 1, step);  // Sous-tableau de droite (i+1 à n-1)
}

void* MergeSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;
    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2)
        return NULL;

    size_t mid = n / 2;

    // Appels récursifs sur la moitié gauche et la moitié droite
    mergeSortRec(pos, c, mid, &shs->step);
    mergeSortRec(pos + mid, c + mid, n - mid, &shs->step);

    // --- FUSION (MERGE) ---
    // Allocation de tampons temporaires pour la fusion
    size_t* temp_pos = (size_t*)malloc(n * sizeof(size_t));
    Color* temp_c = (Color*)malloc(n * sizeof(Color));
    if (!temp_pos || !temp_c) {
        free(temp_pos);
        free(temp_c);
        return NULL;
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

void mergeSortRec(size_t* pos, Color* c, size_t n, size_t* step) {
    double waitingTime = 0.00001;
    size_t stepLim = 1;
    // Cas de base : un tableau de 0 ou 1 élément est déjà trié
    if (n < 2)
        return;

    size_t mid = n / 2;

    // Appels récursifs sur la moitié gauche et la moitié droite
    mergeSortRec(pos, c, mid, step);
    mergeSortRec(pos + mid, c + mid, n - mid, step);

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

void* RadixSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;

    Color* c = shs->colors;
    size_t n = shs->img.height * shs->img.width;
    size_t* pos = shs->positions;
    size_t stepLim = 10;
    double watingTime = 0.00000001;

    if (n < 2)
        return NULL;

    // 1. Recherche de la valeur maximale dans pos pour connaître le nombre de chiffres
    size_t max = pos[0];
    for (size_t i = 1; i < n; i++) {
        if (pos[i] > max) {
            max = pos[i];
        }
    }

    // Allocation des tableaux temporaires de sortie
    size_t* out_pos = (size_t*)malloc(n * sizeof(size_t));
    Color* out_c = (Color*)malloc(n * sizeof(Color));
    if (!out_pos || !out_c) {
        free(out_pos);
        free(out_c);

        return NULL;
    }

    // 2. Tri par comptage pour chaque chiffre (exp = 1, 10, 100, ...)
    for (size_t exp = 1; max / exp > 0; exp *= 10) {
        size_t count[10] = {0};

        // Compte la fréquence des chiffres à la position 'exp'
        for (size_t i = 0; i < n; i++) {
            size_t digit = (pos[i] / exp) % 10;
            count[digit]++;
        }

        // Calcule les positions cumulées (pour préserver la stabilité du tri)
        for (size_t i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        // Construction des tableaux temporaires de droite à gauche (stabilité)
        for (size_t i = n; i > 0; i--) {
            size_t idx = i - 1;
            size_t digit = (pos[idx] / exp) % 10;
            size_t target_idx = count[digit] - 1;

            out_pos[target_idx] = pos[idx];
            out_c[target_idx] = c[idx];

            count[digit]--;
        }

        // Recopie du résultat de cette passe dans les tableaux d'origine
        for (size_t i = 0; i < n; i++) {
            pos[i] = out_pos[i];
            c[i] = out_c[i];
            if (shs->step >= stepLim) {
                WaitTime(watingTime);
                shs->step = 0;
            }
            shs->step += 1;
        }
    }

    // Libération de la mémoire temporaire
    free(out_pos);
    free(out_c);
    return NULL;
}

void* SelectionSortThread(void* st) {
    // TraceLog(LOG_DEBUG, "setting state");
    int retVal = pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    if (retVal > 0) {
        TraceLog(LOG_FATAL, "error : %d", retVal);
        exit(EXIT_FAILURE);
    }
    Shs* shs = (Shs*)st;
    if (st == NULL) {
        return NULL;
    }

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;
    for (size_t i = 0; i < n - 1; i++) {
        size_t min_idx = i;

        // Recherche du plus petit élément dans le reste du tableau
        for (size_t j = i + 1; j < n; j++) {
            if (pos[j] < pos[min_idx]) {
                min_idx = j;
            }
        }

        // Permutation uniquement si un élément plus petit a été trouvé
        if (min_idx != i) {
            // Swap pos
            size_t tempPos = pos[i];
            pos[i] = pos[min_idx];
            pos[min_idx] = tempPos;

            // Swap colors
            Color tempColor = c[i];
            c[i] = c[min_idx];
            c[min_idx] = tempColor;
        }
    }
    return NULL;
}

void* HeapSortThread(void* st) {
    int retVal = pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    if (retVal > 0) {
        TraceLog(LOG_FATAL, "error : %d", retVal);
        exit(EXIT_FAILURE);
    }
    Shs* shs = (void*)st;

    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    // 1. Construction du tas max (Entassement initial)
    for (size_t i = n / 2; i > 0; i--) {
        size_t root = i - 1;
        while (2 * root + 1 < n) {
            size_t child = 2 * root + 1;
            if (child + 1 < n && pos[child + 1] > pos[child]) {
                child++;
            }
            if (pos[root] >= pos[child])
                break;

            // Swap pos
            size_t tmpP = pos[root];
            pos[root] = pos[child];
            pos[child] = tmpP;
            // Swap colors
            Color tmpC = c[root];
            c[root] = c[child];
            c[child] = tmpC;

            root = child;
        }
    }

    // 2. Extraction un par un des éléments du tas
    for (size_t i = n - 1; i > 0; i--) {
        // Déplace la racine actuelle (le max) à la fin
        size_t tmpP = pos[0];
        pos[0] = pos[i];
        pos[i] = tmpP;
        Color tmpC = c[0];
        c[0] = c[i];
        c[i] = tmpC;

        // Rétablit la propriété de tas max sur le tas réduit
        size_t root = 0;
        while (2 * root + 1 < i) {
            size_t child = 2 * root + 1;
            if (child + 1 < i && pos[child + 1] > pos[child]) {
                child++;
            }
            if (pos[root] >= pos[child])
                break;

            tmpP = pos[root];
            pos[root] = pos[child];
            pos[child] = tmpP;
            tmpC = c[root];
            c[root] = c[child];
            c[child] = tmpC;

            root = child;
            if (shs->step == 50) {
                WaitTime(0.0001);
                shs->step = 0;
            }
            shs->step++;
        }
    }
    return NULL;
}

void* ShellSortThread(void* st) {
    int retVal = pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    if (retVal > 0) {
        TraceLog(LOG_FATAL, "error : %d", retVal);
        exit(EXIT_FAILURE);
    }
    Shs* shs = (void*)st;

    size_t stepLim = 50;
    double waitTime = 0.00001;

    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    // Définition de l'écart initial (séquence de Knuth réduite)
    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < n; i++) {
            size_t tempPos = pos[i];
            Color tempColor = c[i];
            size_t j = i;

            while (j >= gap && pos[j - gap] > tempPos) {
                pos[j] = pos[j - gap];
                c[j] = c[j - gap];
                j -= gap;
            }

            pos[j] = tempPos;
            c[j] = tempColor;
            if (shs->step == stepLim) {
                WaitTime(waitTime);
                shs->step = 0;
            }
            shs->step++;
        }
    }
    return NULL;
}

void* CocktailSortThread(void* st) {
    int retVal = pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    if (retVal > 0) {
        TraceLog(LOG_FATAL, "error : %d", retVal);
        exit(EXIT_FAILURE);
    }
    Shs* shs = (void*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    int swapped = 1;
    size_t start = 0;
    size_t end = n - 1;

    while (swapped) {
        swapped = 0;

        // Passe de gauche à droite (comme un bubble sort)
        for (size_t i = start; i < end; i++) {
            if (pos[i] > pos[i + 1]) {
                size_t tmpP = pos[i];
                pos[i] = pos[i + 1];
                pos[i + 1] = tmpP;
                Color tmpC = c[i];
                c[i] = c[i + 1];
                c[i + 1] = tmpC;
                swapped = 1;
            }
        }

        if (!swapped)
            break;

        swapped = 0;
        end--;

        // Passe de droite à gauche
        for (size_t i = end; i > start; i--) {
            if (pos[i - 1] > pos[i]) {
                size_t tmpP = pos[i];
                pos[i] = pos[i - 1];
                pos[i - 1] = tmpP;
                Color tmpC = c[i];
                c[i] = c[i - 1];
                c[i - 1] = tmpC;
                swapped = 1;
            }
        }

        start++;
    }
    return NULL;
}

void* CombSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    int step = 0;
    Shs* shs = (Shs*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    size_t gap = n;
    int swapped = 1;

    while (gap > 1 || swapped) {
        // Réduction du gap avec le facteur de 1.3
        gap = (gap * 10) / 13;
        if (gap < 1)
            gap = 1;

        swapped = 0;

        for (size_t i = 0; i + gap < n; i++) {
            if (pos[i] > pos[i + gap]) {
                // Swap pos
                size_t tempPos = pos[i];
                pos[i] = pos[i + gap];
                pos[i + gap] = tempPos;

                // Swap colors
                Color tempColor = c[i];
                c[i] = c[i + gap];
                c[i + gap] = tempColor;

                swapped = 1;
                if (step == 200) {
                    WaitTime(0.0000001);
                    step = 0;
                }
                step += 1;
            }
        }
    }

    return NULL;
}

void* OddEvenSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    int isSorted = 0;

    while (!isSorted) {
        isSorted = 1;

        // Phase Impaire
        for (size_t i = 1; i < n - 1; i += 2) {
            if (pos[i] > pos[i + 1]) {
                size_t tempPos = pos[i];
                pos[i] = pos[i + 1];
                pos[i + 1] = tempPos;

                Color tempColor = c[i];
                c[i] = c[i + 1];
                c[i + 1] = tempColor;

                isSorted = 0;
            }
        }

        // Phase Paire
        for (size_t i = 0; i < n - 1; i += 2) {
            if (pos[i] > pos[i + 1]) {
                size_t tempPos = pos[i];
                pos[i] = pos[i + 1];
                pos[i + 1] = tempPos;

                Color tempColor = c[i];
                c[i] = c[i + 1];
                c[i + 1] = tempColor;

                isSorted = 0;
            }
        }
    }

    return NULL;
}

void* BitonicSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    // Calcul de la plus grande puissance de 2 immédiatement supérieure ou égale à n
    size_t padded_n = 1;
    while (padded_n < n) {
        padded_n <<= 1;
    }

    // Boucle principale du Bitonic Sort
    for (size_t k = 2; k <= padded_n; k <<= 1) {
        for (size_t j = k >> 1; j > 0; j >>= 1) {
            for (size_t i = 0; i < padded_n; i++) {
                size_t ij = i ^ j;

                if (ij > i) {
                    // Si les deux éléments sont dans les limites réelles du tableau
                    if (i < n && ij < n) {
                        int ascending = ((i & k) == 0);

                        if ((ascending && pos[i] > pos[ij]) || (!ascending && pos[i] < pos[ij])) {
                            // Swap pos
                            size_t tempPos = pos[i];
                            pos[i] = pos[ij];
                            pos[ij] = tempPos;

                            // Swap colors
                            Color tempColor = c[i];
                            c[i] = c[ij];
                            c[ij] = tempColor;
                        }
                    }
                }
            }
        }
    }

    return NULL;
}

void* CycleSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    for (size_t cycle_start = 0; cycle_start < n - 1; cycle_start++) {
        size_t item_pos = pos[cycle_start];
        Color item_color = c[cycle_start];

        // Trouve la position où l'élément doit aller
        size_t pos_idx = cycle_start;
        for (size_t i = cycle_start + 1; i < n; i++) {
            if (pos[i] < item_pos) {
                pos_idx++;
            }
        }

        // Si l'élément est déjà à la bonne place
        if (pos_idx == cycle_start)
            continue;

        // Ignore les doublons
        while (item_pos == pos[pos_idx]) {
            pos_idx++;
        }

        // Place l'élément
        if (pos_idx != cycle_start) {
            size_t tempP = pos[pos_idx];
            pos[pos_idx] = item_pos;
            item_pos = tempP;

            Color tempC = c[pos_idx];
            c[pos_idx] = item_color;
            item_color = tempC;
        }

        // Tourne dans le reste du cycle
        while (pos_idx != cycle_start) {
            pos_idx = cycle_start;

            for (size_t i = cycle_start + 1; i < n; i++) {
                if (pos[i] < item_pos) {
                    pos_idx++;
                }
            }

            while (item_pos == pos[pos_idx]) {
                pos_idx++;
            }

            if (item_pos != pos[pos_idx]) {
                size_t tempP = pos[pos_idx];
                pos[pos_idx] = item_pos;
                item_pos = tempP;

                Color tempC = c[pos_idx];
                c[pos_idx] = item_color;
                item_color = tempC;
            }
        }
    }

    return NULL;
}

static void flip(size_t* pos, Color* c, size_t idx) {
    size_t start = 0;
    while (start < idx) {
        // Swap pos
        size_t tempPos = pos[start];
        pos[start] = pos[idx];
        pos[idx] = tempPos;

        // Swap colors
        Color tempColor = c[start];
        c[start] = c[idx];
        c[idx] = tempColor;

        start++;
        idx--;
    }
}

void* PancakeSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);

    Shs* shs = (Shs*)st;
    if (!shs)
        return NULL;

    size_t n = shs->img.width * shs->img.height;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    if (n < 2)
        return NULL;

    // Réduit progressivement la taille du sous-tableau non trié
    for (size_t curr_size = n; curr_size > 1; curr_size--) {
        // 1. Recherche de l'élément maximal dans pos[0..curr_size-1]
        size_t max_idx = 0;
        for (size_t i = 1; i < curr_size; i++) {
            if (pos[i] > pos[max_idx]) {
                max_idx = i;
            }
        }

        // Si le max n'est pas déjà à sa position finale
        if (max_idx != curr_size - 1) {
            // 2. Retourne le sous-tableau jusqu'au max pour amener le max en position 0
            if (max_idx != 0) {
                flip(pos, c, max_idx);
            }

            // 3. Retourne tout le sous-tableau non trié pour amener le max à la fin (curr_size - 1)
            flip(pos, c, curr_size - 1);
        }
    }

    return NULL;
}

void* ShuffleSortThread(void* st) {
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    Shs* shs = (Shs*)st;
    int n = shs->n;
    size_t* pos = shs->positions;
    Color* c = shs->colors;

    int sorted = 0;
    while (!sorted) {
        sorted = 1;
        for (int i = 0; i < n; i++) {
            if (!(pos[i] == i)) {
                sorted = 0;
                int rand = GetRandomValue(i, n - 1);
                Color temp = c[i];
                c[i] = c[rand];
                c[rand] = temp;

                size_t posTemp = pos[i];
                pos[i] = pos[rand];
                pos[rand] = posTemp;
            }
        }
    }

    return NULL;
}