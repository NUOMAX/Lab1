#include <cstdlib>
#include "log.h"

void generate(World* w)
{
    srand(w->seed + w->cx * 1337 + w->cy * 7331);

    for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
            w->grid[y][x] = (rand() % 100 < 45) ? '#' : '.';

    for (int i = 0; i < 2; i++)
    {
        char next[H][W];

        for (int y = 0; y < H; y++)
        {
            for (int x = 0; x < W; x++)
            {
                int walls = 0;

                for (int yy = -1; yy <= 1; yy++)
                {
                    for (int xx = -1; xx <= 1; xx++)
                    {
                        int ny = y + yy, nx = x + xx;
                        if (ny < 0 || ny >= H || nx < 0 || nx >= W) walls++;
                        else if (w->grid[ny][nx] == '#') walls++;
                    }
                }
                next[y][x] = (walls > 4) ? '#' : '.';
            }
        }
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) w->grid[y][x] = next[y][x];
    }

    for (int y = 0; y < H; y++)
    {
        w->grid[y][0] = '.';
        w->grid[y][W - 1] = '.';
    }

    for (int x = 0; x < W; x++)
    {
        w->grid[0][x] = '.';
        w->grid[H - 1][x] = '.';
    }

    w->grid[H/2][W/2] = '.';
}
