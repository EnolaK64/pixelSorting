#pragma once

#define IMAGE_EXTENTION_FILTER_COUNT 2
static const char* IMAGE_EXTENTION_FILTER[IMAGE_EXTENTION_FILTER_COUNT] = {".png", ".jpg"};

#include <stdio.h>
#include "./raylib.h"

typedef struct RectangleGrid {
    Rectangle bounds;
    Rectangle* recArr;
    int slotX;  // Number of slots in the grid on X
    int slotY;  // Number of slots in the grid on Y

} RectangleGrid;

typedef struct GuiWindow {
    Rectangle bounds;
    float middleX;  // center in X of the GUI
    float middleY;  // center in Y of the GUI
    RectangleGrid grid;
} GuiWindow;

typedef struct ImagePicker {
    FilePathList fileList;
    char** fileNameList;
    Image* previewImages;
    Texture* previewTextures;
    bool* loadedPreviewTextures;
} ImagePicker;

#include "sort.h"

void colorToHex(char* hexstr, Color color);
void* choiceToAlgo(int choiceNumber);
void* getChoice();

bool isImageFile(const char* filePath);
GuiWindow initGui(Rectangle bounds, RectangleGrid grid);
RectangleGrid initGrid(Rectangle bounds, int row, int columns);
ImagePicker initImagePicker(char* dirPath);
Rectangle fitBounds(Rectangle currentBounds, Rectangle maxBounds);
