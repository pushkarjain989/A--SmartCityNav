
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define ROW 5
#define COL 6
#define INF 99999

char grid[ROW][COL] = {
    {'S', '.', '.', '.', '.', '.'},
    {'#', '#', '.', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.'},
    {'.', '#', '#', '#', '.', '#'},
    {'.', '.', '.', '.', '.', 'G'}
};

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int g[ROW][COL];
int f[ROW][COL];
int closed[ROW][COL];

int parentX[ROW][COL];
int parentY[ROW][COL];

int heuristic(int x, int y) {
    return abs(x - 4) + abs(y - 5);
}

void printLists(int open[ROW][COL]) {

    printf("\nOPEN LIST: ");

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {

            if (open[i][j])
                printf("(%d,%d)[f=%d] ", i, j, f[i][j]);
        }
    }

    printf("\nCLOSED LIST: ");

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {

            if (closed[i][j])
                printf("(%d,%d) ", i, j);
        }
    }

    printf("\n");
}

void printPath(int x, int y) {

    if (x == 0 && y == 0)
        return;

    int px = parentX[x][y];
    int py = parentY[x][y];

    printPath(px, py);

    if (grid[x][y] != 'G')
        grid[x][y] = '*';
}

void printGrid() {

    printf("\nFINAL GRID:\n");

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void astar() {

    int open[ROW][COL] = {0};

    int sx = 0, sy = 0;
    int gx = 4, gy = 5;

    int iteration = 1;

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {

            g[i][j] = INF;
            f[i][j] = INF;

            closed[i][j] = 0;

            parentX[i][j] = -1;
            parentY[i][j] = -1;
        }
    }

    g[sx][sy] = 0;
    f[sx][sy] = heuristic(sx, sy);

    open[sx][sy] = 1;

    while (1) {

        int x = -1, y = -1;
        int min = INF;

        // Select minimum f value
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {

                if (open[i][j] && f[i][j] < min) {

                    min = f[i][j];

                    x = i;
                    y = j;
                }
            }
        }

        if (x == -1) {
            printf("\nNo path found!");
            return;
        }

        open[x][y] = 0;
        closed[x][y] = 1;

        printf("\nIteration %d", iteration);
        printf("\nSelected Cell: (%d,%d)", x, y);

        if (x == gx && y == gy) {

            printLists(open);
            printPath(gx, gy);

            printf("\nTotal Path Cost: %d\n", g[gx][gy]);

            printGrid();

            return;
        }

        // Explore four directions
        for (int k = 0; k < 4; k++) {

            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx >= 0 && nx < ROW &&
                ny >= 0 && ny < COL &&
                grid[nx][ny] != '#' &&
                !closed[nx][ny]) {

                int newG = g[x][y] + 1;

                if (newG < g[nx][ny]) {

                    g[nx][ny] = newG;

                    f[nx][ny] = newG + heuristic(nx, ny);

                    parentX[nx][ny] = x;
                    parentY[nx][ny] = y;

                    open[nx][ny] = 1;
                }
            }
        }

        printLists(open);
        iteration++;
    }
}

int main() {

    printf("A* SEARCH - WAREHOUSE ROBOT\n");

    astar();

    return 0;
}
