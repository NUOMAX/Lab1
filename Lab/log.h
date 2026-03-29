#ifndef LOG_H_INCLUDED
#define LOG_H_INCLUDED

const int W = 80;
const int H = 22;

struct World {
    char grid[H][W];
    int x, y, cx, cy;
    unsigned int seed;
    char saveName[32];
};

void movePlayer(World* w, int dx, int dy);
void generate(World* w);

#endif
