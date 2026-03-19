#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 20   
typedef struct {
    int x, y;
    int g, h, f;
    int parentX, parentY;
} Node;

int grid[N][N];


int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}


int isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0);
}


void printPath(Node nodes[N][N], int gx, int gy) {
    if (nodes[gx][gy].parentX == -1) {
        printf("(%d,%d) ", gx, gy);
        return;
    }

    printPath(nodes, nodes[gx][gy].parentX, nodes[gx][gy].parentY);
    printf("(%d,%d) ", gx, gy);
}


void aStar(int sx, int sy, int gx, int gy) {

    int closed[N][N] = {0};
    Node nodes[N][N];

    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            nodes[i][j].f = 9999;
            nodes[i][j].parentX = -1;
            nodes[i][j].parentY = -1;
        }
    }

    nodes[sx][sy].g = 0;
    nodes[sx][sy].h = heuristic(sx,sy,gx,gy);
    nodes[sx][sy].f = nodes[sx][sy].h;

    while (1) {
        int minf = 9999, x = -1, y = -1;


        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                if(!closed[i][j] && nodes[i][j].f < minf){
                    minf = nodes[i][j].f;
                    x = i; y = j;
                }
            }
        }

        if (x == -1) {
            printf("No Path Found\n");
            return;
        }

        closed[x][y] = 1;

        if (x == gx && y == gy) {
            printf("Path:\n");
            printPath(nodes, gx, gy);
            printf("\n");
            return;
        }


        int dx[] = {-1,1,0,0};
        int dy[] = {0,0,-1,1};

        for(int i=0;i<4;i++){
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny) && !closed[nx][ny]) {
                int gNew = nodes[x][y].g + 1;
                int hNew = heuristic(nx,ny,gx,gy);
                int fNew = gNew + hNew;

                if (fNew < nodes[nx][ny].f) {
                    nodes[nx][ny].f = fNew;
                    nodes[nx][ny].g = gNew;
                    nodes[nx][ny].h = hNew;
                    nodes[nx][ny].parentX = x;
                    nodes[nx][ny].parentY = y;
                }
            }
        }
    }
}


void generateGrid(int density) {
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            int r = rand() % 100;
            if (r < density)
                grid[i][j] = 1; // obstacle
            else
                grid[i][j] = 0;
        }
    }
}

int main() {
    int sx=0, sy=0, gx=19, gy=19;

    printf("Obstacle Density (10-low,25-medium,40-high): ");
    int density;
    scanf("%d",&density);

    generateGrid(density);

    grid[sx][sy] = 0;
    grid[gx][gy] = 0;

    aStar(sx, sy, gx, gy);

    return 0;
}