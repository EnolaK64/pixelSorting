#include "../include/loading.h"

Shs initShuffleStructFromImage(const char* path) {
    Image img;
    img = LoadImage(path);
    // ImageRotate(&img, 180);

    TraceLog(LOG_DEBUG, "shuffling");
    float ratio = img.height / (float)img.width;
    ImageResize(&img, 500, 500 * ratio);
    Color* colors = LoadImageColors(img);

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