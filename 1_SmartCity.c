
#include <stdio.h>
#include <limits.h>

#define N 6
#define INF 99999

char nodes[N] = {'A', 'B', 'C', 'D', 'E', 'G'};

int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {0, 0, 0, 3, 5, 0},
    {0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 4},
    {0, 0, 0, 0, 0, 2},
    {0, 0, 0, 0, 0, 0}
};

int h[N] = {7, 6, 5, 4, 2, 0};

void printLists(int open[], int closed[],
                int g[], int f[]) {

    int i;

    printf("\nOPEN LIST: ");
    for (i = 0; i < N; i++) {
        if (open[i])
            printf("%c(f=%d) ", nodes[i], f[i]);
    }

    printf("\nCLOSED LIST: ");
    for (i = 0; i < N; i++) {
        if (closed[i])
            printf("%c ", nodes[i]);
    }
    printf("\n");
}

void printPath(int parent[], int goal) {

    int path[N], count = 0;
    int current = goal;

    while (current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nOptimal Path: ");

    for (int i = count - 1; i >= 0; i--)
        printf("%c ", nodes[path[i]]);

}

void astar(int start, int goal) {

    int open[N] = {0};
    int closed[N] = {0};

    int g[N], f[N], parent[N];

    int current, iteration = 1;

    for (int i = 0; i < N; i++) {
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
    }

    g[start] = 0;
    f[start] = h[start];
    open[start] = 1;

    while (1) {

        current = -1;
        int min = INF;

        // Find node with minimum f value
        for (int i = 0; i < N; i++) {
            if (open[i] && f[i] < min) {
                min = f[i];
                current = i;
            }
        }

        if (current == -1) {
            printf("\nNo path found!");
            return;
        }

        open[current] = 0;
        closed[current] = 1;

        printf("\nIteration %d", iteration);
        printf("\nSelected Node: %c", nodes[current]);

        // Check goal
        if (current == goal) {
            printLists(open, closed, g, f);
            printPath(parent, goal);
            printf("\nTotal Distance: %d\n", g[goal]);
            return;
        }

        // Explore neighbours
        for (int i = 0; i < N; i++) {

            if (graph[current][i] > 0) {

                int newG = g[current] + graph[current][i];

                if (newG < g[i]) {

                    g[i] = newG;
                    f[i] = g[i] + h[i];
                    parent[i] = current;

                    closed[i] = 0;
                    open[i] = 1;
                }
            }
        }

        printLists(open, closed, g, f);
        iteration++;
    }
}

int main() {

    int start = 0;  // A
    int goal = 5;   // G

    printf("A* SEARCH - SMART CITY NAVIGATION\n");

    astar(start, goal);

    return 0;
}
