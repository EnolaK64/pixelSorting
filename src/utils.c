#include "../include/utils.h"

void colorToHex(char* hexstr, Color color) {
    // printf("%2x%2x%2x%2x\n", color.r, color.g, color.g, color.a);
    sprintf(hexstr, "%2x%2x%2x%2x", color.r, color.g, color.g, color.a);
}

void displayChoices() {
    for (size_t i = 0; i < SORTING_ALGO_COUNT; i++) {
        printf("%ld) %s\n", i + 1, sortingAlgoStr[i]);
    }
}