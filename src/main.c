#include "../include/sort.h"

#define MAX_LENGTH_PATH 100
#define DEFAULT_FILE_PATH "./assets/rainbow.png"
int main(int argc, char** argv) {
    char filePath[MAX_LENGTH_PATH];
    Shs shs;
    if (argc == 2) {
        snprintf(filePath, MAX_LENGTH_PATH, "./assets/%s.png", argv[1]);
        if (!FileExists(filePath)) {
            strcpy(filePath, DEFAULT_FILE_PATH);
        }
    } else {
        strcpy(filePath, DEFAULT_FILE_PATH);
    }
    shs = initShuffleStructFromImage(filePath);

    // Uncomment this line to export image to file
    //  ExportImageAsCode(shs.img, "./include/.h");

    SetTraceLogLevel(LOG_DEBUG);
    TraceLog(LOG_DEBUG, "%d", argc);
    SetTargetFPS(60);

    // Display options
    // displayChoices();
    // displayChoicesNcurses();
    printf("Votre choix -> ");
    int choiceNumber;
    scanf("%d", &choiceNumber);

    void* sortFunction = choiceToAlgo(choiceNumber);

    InitWindow(shs.img.width, shs.img.height, "raylib example - sorting pixels");

    shuffleColors(&shs);
    // moduloShuffle(&shs);
    SetWindowIcon(shs.img);

    pthread_t tread = 0;
    int step = 0;
    while (!WindowShouldClose()) {
        // if (step >= 100000) {
        BeginDrawing();
        int keyPressed = GetKeyPressed();
        if (keyPressed == KEY_SPACE) {
            pthread_create(&tread, NULL, sortFunction, (void*)&shs);
        }

        ClearBackground(RAYWHITE);
        // drawColors(&shs);
        drawColors(&shs);
        // WaitTime(0.00001);
        DrawFPS(0, 0);
        // step = 0;
        EndDrawing();
        // }
        // step++;

        // DrawTexture(texture, 0, 0, WHITE);
    }

    // pthread_join(bubbleTread, NULL);
    pthread_cancel(tread);
    CloseWindow();

    deinitShuffleStruct(&shs);

    return 0;
}