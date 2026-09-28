#pragma once

#include "sort.h"

enum ITERFACES {
    I_IMAGE_PICKER,
    I_ALGO_PICKER,
    I_WAITING_SORT,
    I_SORTING,
    I_CLOSING
};

void drawColors(Shs* shs);
void drawColors2(Shs* shs);
void displayChoices();
int displayImagePicker(GuiWindow guiWindow, ImagePicker imgPicker);
void* displayChoicesGUI(GuiWindow gChoices);
void displayChoicesNcurses();
