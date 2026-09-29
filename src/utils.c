#include "../include/utils.h"

void colorToHex(char* hexstr, Color color) {
    // printf("%2x%2x%2x%2x\n", color.r, color.g, color.g, color.a);
    sprintf(hexstr, "%2x%2x%2x%2x", color.r, color.g, color.g, color.a);
}

void* choiceToAlgo(int choiceNumber) {
    void* sortFunction = NULL;
    if (choiceNumber) {
        choiceNumber -= 1;
        switch (choiceNumber) {
#define X(name) \
    case name:  \
        return name##SortThread;
            SORTALGO
#undef X
            default:
                return NULL;
        }
    } else {
        exit(EXIT_SUCCESS);
    }
    return NULL;
}

void* getChoice() {
    int choice;
    void* sortAlgo = NULL;
    do {
        displayChoices();
        printf("Your choice --> ");
        scanf("%d", &choice);
        sortAlgo = choiceToAlgo(choice);

        // In case of a bad number
        if (sortAlgo == NULL) {
            TraceLog(LOG_WARNING, "Bad selection. Try again");
        }
    } while (sortAlgo == NULL);
    return sortAlgo;
}

RectangleGrid initGrid(Rectangle bounds, int row, int columns) {
    RectangleGrid grid = {};
    grid.slotX = row;
    grid.slotY = columns;
    grid.bounds = bounds;

    int n = row * columns;
    grid.recArr = MemAlloc(sizeof(Rectangle) * n);
    if (grid.recArr == NULL) {
        TraceLog(LOG_FATAL, "Failed to MemAlloc");
        exit(EXIT_FAILURE);
    }

    float slotWidth = bounds.width / columns;
    float slotHeight = bounds.height / row;
    // sleep(1);
    // printf("1");  // cette ligne là

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < columns; j++) {
            Rectangle slot = {(int)slotWidth * j + bounds.x, (int)slotHeight * i + bounds.y, slotWidth, slotHeight};
            grid.recArr[(int)(i * columns) + j] = slot;
        }
    }

    return grid;
}

GuiWindow initGui(Rectangle bounds, RectangleGrid grid) {
    GuiWindow guiChoices = {};
    guiChoices.bounds = bounds;
    guiChoices.grid = grid;
    guiChoices.middleX = GetRenderWidth() / (float)2;
    guiChoices.middleY = GetRenderHeight() / (float)2;

    return guiChoices;
}

ImagePicker initImagePicker(char* dirPath) {
    ImagePicker imgPicker;
    FilePathList imageFileList;

    FilePathList fileList = LoadDirectoryFiles(dirPath);

    Image* imageList = MemAlloc(sizeof(Image) * fileList.count);
    Texture* textureList = MemAlloc(sizeof(Texture) * fileList.count);
    char** imageNameList = MemAlloc(sizeof(char*) * fileList.count);
    char** imagePathList = MemAlloc(sizeof(char*) * fileList.count);
    bool* loadedPreviewTextures = MemAlloc(sizeof(bool) * fileList.count);

    size_t imageCount = 0;

    for (size_t i = 0; i < fileList.count; i++) {
        char* filePath = fileList.paths[i];

        if (isImageFile(filePath)) {
            Image img = LoadImage(filePath);

            if (IsImageValid(img)) {
                TraceLog(LOG_INFO, "Loaded image: %s", filePath);

                Rectangle imgMaxBounds = {0, 0, 1280, 720};
                Rectangle currenctBounds = {0, 0, img.width, img.height};
                Rectangle finalBounds = fitBounds(currenctBounds, imgMaxBounds);
                ImageResize(&img, finalBounds.width, finalBounds.height);

                imageList[imageCount] = img;
                imageNameList[imageCount] = GetFileName(filePath);
                imagePathList[imageCount] = filePath;
                imageCount++;
            } else {
                UnloadImage(img);
            }
        }
    }

    // UnloadDirectoryFiles(fileList);

    MemRealloc(imageNameList, sizeof(char*) * imageCount);
    MemRealloc(imagePathList, sizeof(char*) * imageCount);
    MemRealloc(imageList, sizeof(Image) * imageCount);
    MemRealloc(textureList, sizeof(Texture) * imageCount);
    MemRealloc(loadedPreviewTextures, sizeof(bool) * imageCount);

    for (size_t i = 0; i < imageCount; i++) {
        loadedPreviewTextures[i] = false;
    }

    imageFileList.count = imageCount;
    imageFileList.paths = imagePathList;

    imgPicker.fileList = fileList;
    imgPicker.previewImages = imageList;
    imgPicker.fileNameList = imageNameList;
    imgPicker.previewTextures = textureList;
    imgPicker.loadedPreviewTextures = loadedPreviewTextures;
    imgPicker.fileList = imageFileList;

    return imgPicker;
}

bool isImageFile(const char* filePath) {
    const char* extention = GetFileExtension(filePath);
    bool isImageFile = false;
    const char* test[] = {".jpg", ".png"};
    for (size_t i = 0; i < IMAGE_EXTENTION_FILTER_COUNT; i++) {
        if (extention != NULL) {
            if (strcmp(extention, IMAGE_EXTENTION_FILTER[i]) == 0) {
                isImageFile = true;
                break;
            }
        }
    }
    return isImageFile;
}

Rectangle fitBounds(Rectangle currentBounds, Rectangle maxBounds) {
    float scale_w = maxBounds.width / currentBounds.width;
    float scale_h = maxBounds.height / currentBounds.height;

    float scale = scale_w;
    if (scale_w > scale_h) {
        scale = scale_h;
    }

    Rectangle newBounds = {0, 0, currentBounds.width * scale, currentBounds.height * scale};

    return newBounds;
}