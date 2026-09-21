#include "../include/sort.h"
#define MAX_LENGTH_PATH 100

int main(int argc, char** argv) {
    char filePath[MAX_LENGTH_PATH];
    Shs shs;
    if (argc == 2) {
        snprintf(filePath, MAX_LENGTH_PATH, "./assets/%s.png", argv[1]);
    } else {
        strcpy(filePath, "france.png");
    }
    shs = initShuffleStructFromImage(filePath);

    SetTraceLogLevel(LOG_DEBUG);
    TraceLog(LOG_DEBUG, "%d", argc);
    SetTargetFPS(60);

    // Display options
    displayChoices();
    printf("Votre choix -> ");
    int choiceNumber;
    scanf("%d", &choiceNumber);
    void* sortFunction = NULL;

    if (choiceNumber) {
        choiceNumber--;
        switch (choiceNumber) {
            case MERGE:
                sortFunction = merge_sortThread;
                break;
            case QUICK:
                sortFunction = quick_sortThread;
                break;
            case BUBBLE:
                sortFunction = bubbleSortThread;
                break;
            case GNOME:
                sortFunction = gnomeSort;
                break;
            case BINARY:
                sortFunction = binary_insertion_sort;
                break;
            default:
                printf("Incorrect input\n");
                exit(EXIT_FAILURE);
        }

    } else {
        printf("Incorrect input\n");
        exit(EXIT_FAILURE);
    }

    InitWindow(shs.img.width, shs.img.height, "raylib example - sorting pixels");
    shuffleColors(&shs);

    pthread_t tread = 0;
    int step = 0;
    while (!WindowShouldClose()) {
        if (step >= 10) {
            BeginDrawing();

            int keyPressed = GetKeyPressed();
            if (keyPressed == KEY_SPACE) {
                pthread_create(&tread, NULL, sortFunction, (void*)&shs);
            }

            ClearBackground(RAYWHITE);
            drawColors(&shs);
            WaitTime(0.00001);
            DrawFPS(0, 0);
            EndDrawing();
            step = 0;
        }
        step++;

        // DrawTexture(texture, 0, 0, WHITE);
    }

    // pthread_join(bubbleTread, NULL);
    CloseWindow();

    deinitShuffleStruct(&shs);

    return 0;
}