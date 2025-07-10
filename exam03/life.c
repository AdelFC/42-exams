#include "life.h"

char **create_board(int w, int h)
{
    char **b = malloc(h * sizeof(char*));
    int y = 0;
    while (y < h)
    {
        b[y] = malloc(w);
        int x = 0;
        while (x < w)
        {
            b[y][x] = ' ';
            x++;
        }
        y++;
    }
    return b;
}

void draw(char **b, int w, int h)
{
    int x = 0, y = 0, pen = 0;
    char c;

    while(read(0, &c, 1) > 0)
    {
        if (c == 'x')
        {
            pen = !pen;
            if (pen)
                b[y][x] = '0';
        }
        else if (c == 'w' && y > 0)
        {
            y--;
            if (pen)
                b[y][x] = '0';
        }
        else if (c == 's' && y < h-1)
        {
            y++;
            if (pen)
                b[y][x] = '0';
        }
        else if (c == 'a' && x > 0)
        {
            x--;
            if (pen)
                b[y][x] = '0';
        }
        else if (c == 'd' && x < w-1)
        {
            x++;
            if (pen)
                b[y][x] = '0';
        }
    }
}
void evolve(char **b, int w, int h)
{
    char** tmp = create_board(w, h);
    int y = 0;
    while (y < h)
    {
        int x = 0;
        while(x < w)
        {
            int n = neighbors(b, w, h, x, y);
            if (b[y][x] == '0')
                tmp[y][x] = (n == 2 || n == 3) ? '0' : ' ';
            else
                tmp[y][x] = (n == 3) ? '0' : ' ';
            x++;
        }
        y++;
    }
    y = 0;
    while (y < h)
    {
        int x = 0;
        while(x < w)
        {
            b[y][x] = tmp[y][x];
            x++;
        }
        y++;
    }
    free_board(tmp, h);
}

void free_board(char** b, int h)
{
    int i = 0;
    while (i < h)
    {
        free(b[i++]);
    }
    free(b);
}

int neighbors(char **b, int w, int h, int x, int y)
{
    int n = 0;
    int dy = -1;
    while (dy < 2)
    {
        int dx = -1;
        while (dx < 2)
        {
            int nx = x + dx;
            int ny = y + dy;
            if (!(dy ==0 && dx ==0))
            {
                if (nx >= 0 && nx < w && ny >=0 && ny < h && b[ny][nx] == '0')
                    n++;
            }
            dx++;
        }
        dy++;
    }
    return n;
}

void print_board(char** b, int w, int h)
{
    int y = 0;
    while (y < h)
    {
        int x = 0;
        while (x < w)
            putchar(b[y][x++]);
        putchar('\n');
        y++;
    }
}


int main(int argc, char **argv)
{
    if (argc !=  4)
        return 1;

    int w = atoi(argv[1]);
    int h = atoi(argv[2]);
    int iter = atoi(argv[3]);

    char **b = create_board(w, h);
    draw(b, w, h);

    while(iter--)
        evolve(b, w, h);

    print_board(b, w, h);
    free_board(b, h);

    return 0;
}