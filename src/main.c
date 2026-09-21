#include "../include/sort.h"

int main(void) {
    // Image img = LoadImage("./assets/image.png");
    Shs shs = initShuffleStructFromImage("./assets/france.png");
    // Color* colors = LoadImageColors(img);

    SetTargetFPS(60);

    InitWindow(1000, 1000, "raylib example - sorting pixels");
    // InitWindow(shs.img.width, shs.img.height, "raylib example - sorting pixels");
    // Texture2D texture = LoadTextureFromImage(img);
    shuffleColors(&shs);

    // gnState st = genGnState(shs.img.width * shs.img.height, shs.img.width);
    // fsState st = genFsState(shs.img.width * shs.img.height, shs.img.width * shs.img.height * 50);
    // qsState st = genState(shs.img.width * shs.img.height, shs.img.width * shs.img.height * 50);
    // blState st = genBlState(shs.img.width * shs.img.height, shs.img.width * shs.img.height * 20);
    // size_t step = 0;
    pid_t pid;
    pthread_t tread;
    pthread_create(&tread, NULL, gnomeSort, (void*)&shs);
    // bubbleSortThread((void*)&shs);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // if (IsTextureValid(texture) || IsImageValid(img)) {
        //     DrawRectangle(0, 0, 100, 100, BLACK);
        // }
        if (IsKeyReleased(KEY_B)) {
            printf("salut");
        }
        // bubbleSort(&shs, &st);

        // gnomeSort(&shs, &st);
        // binary_insertion_sort_step(&shs, &st);

        // draw color array
        // LoadTextureFromImage();
        // if (step == 1000) {
        drawColors(&shs);
        // }

        // step++;
        // DrawTexture(texture, 0, 0, WHITE);
        DrawFPS(0, 0);

        EndDrawing();
    }

    // pthread_join(bubbleTread, NULL);
    CloseWindow();

    deinitShuffleStruct(&shs);

    return 0;
}