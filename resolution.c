#include "life.h"
#include <asm-generic/errno.h>

int countNeighbors(int **grid, int y, int x, int rows, int cols) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0)
        continue;

      int new_row = y + i;
      int new_col = x + j;
      if (new_row >= 0 && new_row < rows && new_col >= 0 && new_col < cols)
        count += grid[new_row][new_col];
    }
  }

  return (count);
}

void iterate(int **grid, int **tmp_grid, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      int neighbors = countNeighbors(grid, i, j, rows, cols);

      if (grid[i][j])
        tmp_grid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
      else
        tmp_grid[i][j] = (neighbors == 3) ? 1 : 0;
    }
  }
}
