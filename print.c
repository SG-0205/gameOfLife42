#include "life.h"
#include <stdio.h>

void printGrid(int **grid, int rows, int cols) {
  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++)
      putchar(grid[y][x] ? 'O' : ' ');
    putchar('\n');
  }
}

void freeAll(char *command_chain, int **grid, int **tmp_grid, int rows,
             int cols) {
  for (int i = 0; i < rows; i++) {
    free(grid[i]);
    free(tmp_grid[i]);
  }

  free(grid);
  free(tmp_grid);
  free(command_chain);
}
