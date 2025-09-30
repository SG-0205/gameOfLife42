#include "life.h"

int ftStrlen(char *str) {
  if (!str)
    return (0);

  int i = 0;
  while (str[i])
    i++;

  return (i);
}

char *readCommand(void) {
  char *command_chain = NULL;
  char buf[1];
  int cc_i = 0;

  while (read(STDIN_FILENO, buf, 1) > 0) {
    command_chain = (char *)realloc(command_chain, sizeof(char) * (cc_i + 1));
    if (!command_chain)
      return (NULL);
    command_chain[cc_i] = buf[0];
    cc_i++;
  }
  if (cc_i == 0) {
    free(command_chain);
    return (NULL);
  }

  command_chain = (char *)realloc(command_chain, sizeof(char) * (cc_i + 1));
  if (!command_chain)
    return (NULL);
  command_chain[cc_i] = 0;

  return (command_chain);
}

static int isAllowed(char cmd) {
  for (int i = 0; i < A_C_SIZE; i++)
    if (ALLOWED_CMDS[i] == cmd)
      return (1);

  return (0);
}

static void fillGrid(int **grid, char *command_chain, int rows, int cols) {
  int x = 0, y = 0, pen_state = 0;
  for (int i = 0; i < ftStrlen(command_chain); i++) {
    if (!isAllowed(command_chain[i]))
      continue;

    char cmd = command_chain[i];

    if (cmd == 'x')
      pen_state = (pen_state == 0 ? 1 : 0);
    else if (cmd == 'w')
      y = (y > 0 ? y - 1 : y);
    else if (cmd == 's')
      y = (y < rows - 1 ? y + 1 : y);
    else if (cmd == 'a')
      x = (x > 0 ? x - 1 : x);
    else if (cmd == 'd')
      x = (x < cols - 1 ? x + 1 : x);

    if (pen_state == 1)
      grid[y][x] = 1;
  }
}

int **buildGrid(char *command_chain, int rows, int cols) {
  int **grid = (int **)malloc(sizeof(int *) * (rows + 1));
  if (!grid)
    return (NULL);

  for (int y = 0; y < rows; y++) {
    grid[y] = (int *)malloc(sizeof(int) * (cols + 1));
    if (!grid[y]) {
      for (int i = --y; i >= 0; i--)
        free(grid[i]);

      free(grid);
      return (NULL);
    }
    for (int x = 0; x < cols; x++)
      grid[y][x] = 0;
  }
  if (command_chain)
    fillGrid(grid, command_chain, rows, cols);

  return (grid);
}

void copyGrid(int **dest, int **src, int rows, int cols) {
  for (int y = 0; y < rows; y++)
    for (int x = 0; x < cols; x++)
      dest[y][x] = src[y][x];
}
