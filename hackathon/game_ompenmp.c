#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#ifdef _OPENMP
#include <omp.h>
#endif

#define WIDTH 50
#define HEIGHT 20
#define GENERATIONS 100

int grid[HEIGHT][WIDTH];
int newGrid[HEIGHT][WIDTH];

void display(int gen) {
    printf("\033[2J\033[H");
    printf("Generation: %d\n", gen);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x] ? '#' : '.');
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;

            int nx = (x + dx + WIDTH) % WIDTH;
            int ny = (y + dy + HEIGHT) % HEIGHT;

            count += grid[ny][nx];
        }
    }

    return count;
}

void nextGeneration() {
#pragma omp parallel for collapse(2) schedule(static)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(x, y);
            int alive = grid[y][x];

            if (alive && (neighbors == 2 || neighbors == 3)) {
                newGrid[y][x] = 1;
            } else if (!alive && neighbors == 3) {
                newGrid[y][x] = 1;
            } else {
                newGrid[y][x] = 0;
            }
        }
    }

#pragma omp parallel for collapse(2) schedule(static)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

void initializeRandom() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;
        }
    }
}

int main() {
    initializeRandom();

    for (int gen = 0; gen < GENERATIONS; gen++) {
        display(gen);
        nextGeneration();
        usleep(100000);
    }

    return 0;
}