#include "../include/display.h"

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

void drawColors2(Shs* shs) {
    int width = shs->img.width;
    int height = shs->img.height;
    Image newImg = ImageFromImage(shs->img, (Rectangle){0, 0, width, height});
    Texture tex = LoadTextureFromImage(newImg);
    UnloadImage(newImg);
    DrawTexture(tex, 0, 100, WHITE);
    // UnloadTexture(tex);
}

void displayChoices() {
    for (size_t i = 0; i < SORTING_ALGO_COUNT; i++) {
        printf("%ld) %s\n", i + 1, sortingAlgoStr[i]);
    }
}