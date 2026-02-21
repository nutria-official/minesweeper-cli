#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define GRID_SIZE 16

typedef enum states {
  seen,
  hidden,
  flagged,
} state;

typedef struct cells {
  bool is_bomb;
  state state;
  int surrounding_bombs;
} cell[GRID_SIZE][GRID_SIZE];

void generate_map(cell* grid, const int *SEED);
void update_cell(cell* grid, const int x, const int y);
void draw(cell* grid);

int main() {
  const int SEED = 67;
  srand(SEED);
  cell map[GRID_SIZE][GRID_SIZE];
  generate_map(*map, &SEED);
  draw(*map);
  return 0;
}

void generate_map(cell* grid, const int *SEED) {
  const float chance_for_bomb = 0.2; // Has to be divisable with 10 without remainder.
  const int bomb_factor = ceil(10 * chance_for_bomb); 

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
    grid[i][j]->state = hidden;
    grid[i][j]->surrounding_bombs = 0;
    }
  }
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() % 10 - bomb_factor == 0) {
        grid[i][j]->is_bomb = true;
        update_cell(grid,i + 1, j);
        update_cell(grid, i + 1, j + 1);
        update_cell(grid, i + 1, j - 1);
        update_cell(grid, i - 1, j);
        update_cell(grid, i - 1, j + 1);
        update_cell(grid, i - 1, j - 1);
        update_cell(grid, i, j + 1);
        update_cell(grid, i, j - 1);
      }
    } 
  } 
}

void update_cell(cell* grid, const int x, const int y) {
  if (x >= 0 && x <= GRID_SIZE - 1 && y > 0 && y <= GRID_SIZE - 1) {
    grid[x][y]->surrounding_bombs++;
  }
}

void update() {
}

void draw(cell* grid) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d  ", grid[i][j]->surrounding_bombs);
    } 
    printf("\n");
  } 
}




