#include "../include/display.h"

#include <locale.h>
#include <ncurses.h>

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
    Image newImg = GenImageColor(width, height, WHITE);
    for (size_t x = 0; x < (size_t)width; x++) {
        for (size_t y = 0; y < (size_t)height; y++) {
            Color color = shs->colors[(int)(y * width) + x];
            ImageDrawPixel(&newImg, x, y, color);
        }
    }
    if (IsTextureValid(shs->txr)) {
        UnloadTexture(shs->txr);
    }
    shs->txr = LoadTextureFromImage(newImg);
    UnloadImage(newImg);
    DrawTexture(shs->txr, 0, 0, WHITE);
    // UnloadTexture(tex);
}

void displayChoices() {
    printf("0) Exit\n");
    for (size_t i = 0; i < SORTING_ALGO_COUNT; i++) {
        printf("%ld) %s\n", i + 1, sortingAlgoStr[i]);
    }
}

void* displayChoicesGUI(GuiWindow gChoices) {
    void* sortFunction = NULL;

    SetWindowTitle("Choose a sorting algoritm");

    for (int i = 0; i < SORTING_ALGO_COUNT + 1; i++) {
        const char* algoName = sortingAlgoStr[i];
        int choice = i + 1;

        // TraceLog(LOG_WARNING, "%s", algoName);
        Rectangle slot = gChoices.grid.recArr[i];
        if (GuiButton(slot, algoName)) {
            if (i == SORTING_ALGO_COUNT) {
                choice = 0;
            }
            printf("choice : %d, algoName:  %s\n", choice, algoName);
            sortFunction = choiceToAlgo(choice);
        }
    }
    return sortFunction;
}

int displayImagePicker(GuiWindow guiWindow, ImagePicker imgPicker) {
    float width = guiWindow.bounds.width, height = guiWindow.bounds.height;
    float middleX = guiWindow.middleX, middleY = guiWindow.middleY;

    Rectangle listBounds = {0, 0, width / 2, height};

    int scrollIndex = -1;
    int active = -1;
    int focus = -1;

    GuiListViewEx(listBounds, imgPicker.fileNameList, imgPicker.fileList.count, &scrollIndex, &active, &focus);

    if (focus > -1) {
        Texture txr;
        Image previewImage = imgPicker.previewImages[focus];
        if (imgPicker.loadedPreviewTextures[focus] == false) {
            Image resizedImg = ImageCopy(previewImage);
            Rectangle prvImageMaxBounds = {listBounds.width, 0, width / 2, height};
            Rectangle currentBounds = {0, 0, resizedImg.width, resizedImg.height};
            Rectangle prvImageBounds = fitBounds(currentBounds, prvImageMaxBounds);

            ImageResize(&resizedImg, prvImageBounds.width, prvImageBounds.height);
            txr = LoadTextureFromImage(resizedImg);

            imgPicker.previewTextures[focus] = txr;
            imgPicker.loadedPreviewTextures[focus] = true;

            UnloadImage(resizedImg);
        } else {
            txr = imgPicker.previewTextures[focus];
        }

        DrawTexture(txr, listBounds.width, listBounds.y, WHITE);
    }

    // printf("scroll %d active %d focus %d\n", scrollIndex, active, focus);
    // exit(EXIT_FAILURE);
    return active;
}

/*void displayChoicesNcurses() {
    initscr();
    noecho();

    setlocale(LC_ALL, "");
    char* str = "Hello guys";
    size_t len = strlen(str);
    // attron(A_STANDOUT);
    move(LINES / 2 - len / 2, COLS / 2);
    printw("%s\n ", str);
    printw("%d", KEY_A);
    move(0, 1);
    refresh();
    int chrRet = 0;
    int isEscape = 0;
    while (chrRet != '\n') {
        // chrRet = getch();
        keypad(stdscr, TRUE);
        int x = 0, y = 0;
        // printw("%d", chrRet);
        printw("%d ", chrRet);

        switch (chrRet) {
            case 127:
                getyx(stdscr, y, x);
                move(y, x - 1);
                // delch();
                addch(' ');
                move(y, x - 1);
                break;
            case 27:
                isEscape = 1;

                addch('.');
                break;
                // default:
                //     if (chrRet >= 65 || chrRet < 126) {
                //         printw("%s", unctrl(chrRet));
                //     }
                //     break;
        }
    }
    endwin();
    // getch();
}*/