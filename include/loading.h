#pragma once

#include "sort.h"

Shs initShuffleStructFromPath(const char* path);
Shs initShuffleStructFromImage(Image img);
size_t* initPositions(Image img);

void deinitShuffleStruct(Shs* shs);
