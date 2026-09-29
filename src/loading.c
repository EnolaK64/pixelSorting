#include "../include/loading.h"

Shs initShuffleStructFromPath(const char* path) {
    Image img;
    img = LoadImage(path);

    Color* colors = LoadImageColors(img);
    size_t* positions = initPositions(img);

    return (Shs){colors, .positions = positions, .img = img, .n = img.width * img.height, .step = 0};
}

Shs initShuffleStructFromImage(Image img) {
    Color* colors = LoadImageColors(img);
    Image newImage = ImageCopy(img);
    size_t* positions = initPositions(img);

    return (Shs){.colors = colors, .positions = positions, .img = newImage, .n = img.width * img.height, .step = 0};
}

size_t* initPositions(Image img) {
    size_t n = img.width * img.height;
    size_t* positions = MemAlloc(sizeof(size_t) * n);

    if (positions == NULL) {
        exit(EXIT_FAILURE);
    }

    TraceLog(LOG_DEBUG, "Loading positions");
    for (size_t i = 0; i < n; i++) {
        positions[i] = i;
    }
    return positions;
}

void deinitShuffleStruct(Shs* shs) {
    UnloadImageColors(shs->colors);
    UnloadImage(shs->img);
    free(shs->positions);
    shs->n = 0;
    shs->step = 0;
    shs->positions = NULL;
}