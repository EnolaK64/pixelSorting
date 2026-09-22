#pragma once

#include <stdio.h>
#include "./raylib.h"
#include "sort.h"

void colorToHex(char* hexstr, Color color);
void displayChoices();
void* choiceToAlgo(int choiceNumber);