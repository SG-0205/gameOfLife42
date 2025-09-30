#include "life.h"
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc != 4)
    return (1);

  int cols = atoi(argv[1]);
  int rows = atoi(argv[2]);
  int iterations = atoi(argv[3]);
  if (cols < 1 || rows < 1 || iterations < 0)
    return (1);

  char *command_chain = readCommand();
  if (!command_chain)
    return (1);
  int **grid = buildGrid(command_chain, rows, cols);
  if (!grid) {
    free(command_chain);
    return (1);
  }
  int **tmp_grid = buildGrid(NULL, rows, cols);
  if (!tmp_grid) {
    free(grid);
    free(command_chain);

    return (1);
  }

  printGrid(grid, rows, cols);
  while (iterations-- > 0) {
    iterate(grid, tmp_grid, rows, cols);
    copyGrid(grid, tmp_grid, rows, cols);
  }

  printGrid(grid, rows, cols);
  freeAll(command_chain, grid, tmp_grid, rows, cols);

  return (0);
}
