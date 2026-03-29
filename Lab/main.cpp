#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstring>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

#include "log.h"
#include "save.h"

int getKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224)
    {
        switch(_getch())
        {
            case 72: return 'w'; case 80: return 's';
            case 75: return 'a'; case 77: return 'd';
        }
    }
    return ch;
#else
    struct termios oldt, newt;
    tcgetattr(0, &oldt); newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int ch = getchar();
    if (ch == 27)
    {
        if (getchar() == '[')
        {
            switch(getchar())
            {
                case 'A': ch = 'w'; break; case 'B': ch = 's'; break;
                case 'D': ch = 'a'; break; case 'C': ch = 'd'; break;
            }
        }
    }
    tcsetattr(0, TCSANOW, &oldt);
    return ch;
#endif
}

void fastDraw(World* w)
{
    static char buf[32768];
    int p = 0;

    p += sprintf(buf + p, "\033[H\033[1;33m HERO: %s | POS: %d:%d | SEED: %u \033[0m\n", w->saveName, w->cx, w->cy, w->seed);

    for (int i = 0; i < W + 2; i++) buf[p++] = '-';
    buf[p++] = '\n';

    for (int y = 0; y < H; y++)
    {
        buf[p++] = '|';

        for (int x = 0; x < W; x++)
        {
            if (x == w->x && y == w->y) p += sprintf(buf + p, "\033[1;32m@\033[0m");
            else if (w->grid[y][x] == '#') p += sprintf(buf + p, "\033[1;30m#\033[0m");
            else p += sprintf(buf + p, "\033[0;34m.\033[0m");
        }
        buf[p++] = '|'; buf[p++] = '\n';
    }

    for (int i = 0; i < W + 2; i++)
    buf[p++] = '-';

    buf[p] = '\0';

    fwrite(buf, 1, p, stdout);
}

int main()
{
    World game;
    bool running = true;

    while (running)
    {
        printf("\033[2J\033[H\033[1;36m=== DUNGEON INFINITY ===\033[0m\n 1. New Game\n 2. Load Slot\n 3. Exit\n");

        int c = getKey();

        if (c == '1')
        {
            printf("\nEnter Name: "); scanf("%31s", game.saveName);

            game.seed = time(0); game.cx = game.cy = 0;
            game.x = W/2; game.y = H/2; generate(&game);

        }
        else if (c == '2')
        {
            printf("\033[2J\033[H--- LOAD SLOT ---\n");

            char sn[32];

            for(int i=1; i<=3; i++) if(getSaveInfo(i, sn)) printf(" %d. %s\n", i, sn); else printf(" %d. [Empty]\n", i);

            int sl = getKey() - '0';

            if (sl < 1 || sl > 3 || !loadGame(&game, sl)) continue;
        }
        else if (c == '3') break; else continue;

        printf("\033[2J");

        while (true)
        {
            fastDraw(&game);
            int k = getKey();
            if (k == 27)
        {
                printf("\033[2J\033[H--- PAUSE ---\n 1,2,3: Save | 4: Resume | 5: Menu\n");

                int p = getKey();

                if (p >= '1' && p <= '3')
                {
                    saveGame(&game, p-'0'); printf("Saved!"); getKey();
                }

                if (p == '5') break;
                printf("\033[2J");
            }

            if (k == 'w')
            movePlayer(&game, 0, -1);

            if (k == 's')
            movePlayer(&game, 0, 1);

            if (k == 'a')
            movePlayer(&game, -1, 0);

            if (k == 'd')
            movePlayer(&game, 1, 0);
        }
    }
    return 0;
}
