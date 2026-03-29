#ifndef SAVE_H_INCLUDED
#define SAVE_H_INCLEDED

#include "log.h"

void saveGame(World* w, int slot);
bool loadGame(World* w, int slot);
bool getSaveInfo(int slot, char* outName);

#endif
