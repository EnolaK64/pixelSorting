#include "../include/utils.h"

void colorToHex(char* hexstr, Color color) {
    // printf("%2x%2x%2x%2x\n", color.r, color.g, color.g, color.a);
    sprintf(hexstr, "%2x%2x%2x%2x", color.r, color.g, color.g, color.a);
}