#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

char **load_grid(const char *filename, int *rows, int *cols) {
  FILE *file = fopen(filename, "r");

  if (!file) {
    printf("can't open file\n");
    return NULL;
  }

  char **grid = NULL;
  char buffer[MAX_LINE];

  int r = 0;
  int c = 0;

  while (fgets(buffer, sizeof(buffer), file)) {
    buffer[strcspn(buffer, "\r\n")] = 0;

    int len = strlen(buffer);

    if (len == 0) {
      continue;
    }

    if (r == 0) {
      c = len;
    }

    char **temp = realloc(grid, sizeof(char *) * (r + 1));

    if (!temp) {
      free_grid(grid, r);
      fclose(file);
      return NULL;
    }

    grid = temp;

    grid[r] = malloc(len + 1);

    if (grid[r]) {
      strcpy(grid[r], buffer);
    }

    r++;
  }

  fclose(file);

  *rows = r;
  *cols = c;

  return grid;
}

void free_grid(char **grid, int rows) {
  if (!grid) {
    return;
  }

  for (int i = 0; i < rows; i++) {
    free(grid[i]);
  }

  free(grid);
}

bool has_tree(int row, int col, char **grid, int rows, int cols) {
  if (row >= 0 && row < rows && col >= 0 && col < cols) {
    return grid[row][col] == '#';
  }

  return false;
}

int find_aligned_squares_at(int r1, int c1, char **grid, int rows, int cols) {
  int rez = 0;

  if (!has_tree(r1, c1, grid, rows, cols)) {
    // skip
    return 0;
  }

  int dim = rows >= cols ? cols : rows;

  for (int d = 1; d < (dim - (r1 > c1 ? r1 : c1)); d++) {
    if (
        // top right
        has_tree(r1, c1 + d, grid, rows, cols)
        // bottom right
        && has_tree(r1 + d, c1 + d, grid, rows, cols)
        // bottom left
        && has_tree(r1 + d, c1, grid, rows, cols)
        //
    ) {
      rez++;
    }
  }

  return rez;
}

int find_rotated_squares_at(int r1, int c1, char **grid, int rows, int cols) {
  int rez = 0;

  if (!has_tree(r1, c1, grid, rows, cols)) {
    // skip
    return 0;
  }

  // Distance x and y between each corner is the same
  for (int dx = 1; c1 + dx < cols; dx++) {
    for (int dy = 0; r1 + dx + dy < rows; dy++) {
      if (
          // right
          has_tree(r1 + dy, c1 + dx, grid, rows, cols) &&
          // botom
          has_tree(r1 + dy + dx, c1 + dx - dy, grid, rows, cols) &&
          // left
          has_tree(r1 + dx, c1 - dy, grid, rows, cols)) {
        rez++;
      }
    }
  }

  return rez;
}

int main(int argc, char **argv) {
  int rows = 0;
  int cols = 0;

  char **grid = load_grid(argc > 1 ? argv[1] : "input.txt", &rows, &cols);

  if (grid == NULL) {
    return 1;
  }

  int aligned_squares_found = 0;
  int rotated_squares_found = 0;

  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      aligned_squares_found += find_aligned_squares_at(r, c, grid, rows, cols);
      rotated_squares_found += find_rotated_squares_at(r, c, grid, rows, cols);
    }
  }

  free_grid(grid, rows);

  printf("Part1: %d\n", aligned_squares_found);
  printf("Part2: %d\n", rotated_squares_found);

  return 0;
}