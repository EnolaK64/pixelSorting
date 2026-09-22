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

void* getUserChoice(int choiceNumber) {
    void* sortFunction = NULL;
    if (choiceNumber) {
        choiceNumber--;
        switch (choiceNumber) {
            case MERGE:
                sortFunction = mergeSortThread;
                break;
            case QUICK:
                sortFunction = quickSortThread;
                break;
            case BUBBLE:
                sortFunction = bubbleSortThread;
                break;
            case GNOME:
                sortFunction = gnomeSort;
                break;
            case BINARY:
                sortFunction = binaryInsertionSort;
                break;
            case RADIX:
                sortFunction = radixSort;
                break;
            case SELECTION:
                sortFunction = selectionSort;
                break;
            default:
                printf("Incorrect input\n");
                exit(EXIT_FAILURE);
        }
    } else {
        printf("Incorrect input\n");
        exit(EXIT_FAILURE);
    }
    return NULL;
}