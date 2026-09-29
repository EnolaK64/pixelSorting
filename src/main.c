
#include "../include/sort.h"

int main(int argc, char** argv) {
    pthread_t thread = 0;
    void* sortFunction = NULL;
    int interface = I_IMAGE_PICKER;

    SetTraceLogLevel(LOG_WARNING);
    SetTargetFPS(60);

    // displayChoicesGUI();
    Shs shs;
    shs.n = 0;
    Rectangle imageBounds;
    Rectangle guiBounds = {0, 0, 600, 400};
    Rectangle gridBounds = {0, 0, guiBounds.width, guiBounds.height};
    RectangleGrid grid = initGrid(gridBounds, 5, 5);
    GuiWindow guiWindow = initGui(guiBounds, grid);

    InitWindow(guiBounds.width, guiBounds.height, "raylib example - sorting pixels");

    int monitor = 0;
    int screenMiddleX = GetMonitorWidth(monitor) / 2, screenMiddleY = GetMonitorHeight(monitor) / 2;

    ImagePicker imgPicker = initImagePicker("./assets");

    Font ubuntuFont = LoadFont("font.ttf");
    GuiSetStyle(DEFAULT, TEXT_SIZE, 15);

    if (!IsFontValid(ubuntuFont)) {
        TraceLog(LOG_FATAL, "font invalid");
        exit(EXIT_FAILURE);
    }

    GuiSetFont(ubuntuFont);

    // customShuffle(&shs);

    bool clicked = false;
    while (interface != I_CLOSING) {
        BeginDrawing();

        int keyPressed = GetKeyPressed();

        ClearBackground(RAYWHITE);
        int pickedImage;
        switch (interface) {
            case I_IMAGE_PICKER:
                pickedImage = displayImagePicker(guiWindow, imgPicker);
                if (pickedImage > -1) {
                    if (shs.n > 0) {
                        deinitShuffleStruct(&shs);
                    }
                    shs = initShuffleStructFromImage(imgPicker.previewImages[pickedImage]);
                    // GuiLock();
                    imageBounds.width = shs.img.width;
                    imageBounds.height = shs.img.height;
                    interface = I_ALGO_PICKER;
                    clicked = true;
                    // skipLoop = true;
                }
                break;

            case I_ALGO_PICKER:
                sortFunction = displayChoicesGUI(guiWindow);

                if (sortFunction != NULL) {
                    if (!clicked) {
                        shuffleColors(&shs);
                        SetWindowSize(imageBounds.width, imageBounds.height);
                        SetWindowPosition(screenMiddleX - imageBounds.width / 2, screenMiddleY - imageBounds.height / 2);
                        interface = I_WAITING_SORT;
                    }
                    clicked = false;
                    // skipLoop = true;
                }
                break;

            case I_WAITING_SORT:
                if (keyPressed == KEY_SPACE) {
                    SetWindowTitle("Sorting...");
                    pthread_create(&thread, NULL, sortFunction, (void*)&shs);
                    interface = I_SORTING;
                    // skipLoop = true;

                    break;
                }
                drawColors2(&shs);
                break;

            case I_SORTING:
                drawColors2(&shs);
                break;
        }

        EndDrawing();

        if (WindowShouldClose()) {
            switch (interface) {
                case I_IMAGE_PICKER:
                    interface = I_CLOSING;
                    break;
                case I_ALGO_PICKER:
                    interface = I_IMAGE_PICKER;
                    break;
                case I_SORTING:
                    pthread_cancel(thread);
                    pthread_join(thread, NULL);
                    // pthread_kill(thread, SIGTERM);
                    interface = I_ALGO_PICKER;
                    SetWindowSize(guiBounds.width, guiBounds.height);
                    SetWindowPosition(screenMiddleX - guiBounds.width / 2, screenMiddleY - guiBounds.height / 2);
                    break;
                case I_WAITING_SORT:
                    SetWindowSize(guiBounds.width, guiBounds.height);
                    SetWindowPosition(screenMiddleX - guiBounds.width / 2, screenMiddleY - guiBounds.height / 2);
                    interface = I_ALGO_PICKER;
            }
        }
    }

    // deinitShuffleStruct(&shs);
    CloseWindow();
    return 0;
}