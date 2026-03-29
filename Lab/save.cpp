#include <cstdio>
#include <cstring>
#include "save.h"

void getFN(char* b, int s)
{
     sprintf(b, "slot%d.dat", s);
}

void saveGame(World* w, int slot)
{
    char fn[32]; getFN(fn, slot);

    FILE* f = fopen(fn, "wb");

    if (f)
    {
        fwrite(w, sizeof(World), 1, f); fclose(f);
    }
}

bool loadGame(World* w, int slot)
{
    char fn[32]; getFN(fn, slot);

    FILE* f = fopen(fn, "rb");

    if (!f) return false;

    fread(w, sizeof(World), 1, f);
    fclose(f);

    return true;
}

bool getSaveInfo(int slot, char* outName)
{
    char fn[32]; getFN(fn, slot);

    FILE* f = fopen(fn, "rb");

    if (!f) return false;
    World tmp;
    fread(&tmp, sizeof(World), 1, f);
    strcpy(outName, tmp.saveName);

    fclose(f);
    return true;
}
