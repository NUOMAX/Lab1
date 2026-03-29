#include "log.h"

void movePlayer(World* w, int dx, int dy)
{
    int nx = w->x + dx;
    int ny = w->y + dy;

    if (nx < 0)
    {
        w->cx--; w->x = W - 1; generate(w); return;
    }
    if (nx >= W)
    {
         w->cx++; w->x = 0; generate(w); return;
    }
    if (ny < 0)
    {
         w->cy--; w->y = H - 1; generate(w); return;
    }
    if (ny >= H)
    {
         w->cy++; w->y = 0; generate(w); return;
    }

    if (w->grid[ny][nx] != '#')
    {
        w->x = nx;
        w->y = ny;
    }
}
