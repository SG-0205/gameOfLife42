#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ALLOWED_CMDS "wasdx"
#define A_C_SIZE 5

char *readCommand(void);
int **buildGrid(char *command_chain, int rows, int cols);
void printGrid(int **grid, int rows, int cols);
void copyGrid(int **dest, int **src, int rows, int cols);
void iterate(int **grid, int **tmp_grid, int rows, int cols);
void freeAll(char *command_chain, int **grid, int **tmp_grid, int rows,
             int cols);
