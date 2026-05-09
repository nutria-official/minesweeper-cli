#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <ncurses.h>
#include <panel.h>
#include <time.h>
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
  char symbol;
} cell[GRID_SIZE][GRID_SIZE];

struct position {
  int x;
  int y;
};

typedef enum scenes {
  menu,
  game,
  end,
} Scene;

void generate_map(cell* grid, const int *SEED);
void update_cell(cell* grid, const int x, const int y);
void draw_game(cell* grid, struct position* pos, WINDOW* board);
void draw_end(cell* grid, struct position* pos, WINDOW* board);
void update_player(cell* grid, struct position* pos, Scene *scene);
void update_state(cell* grid, struct position* pos, Scene *scene);
void dfs(cell* grid, const int x, const int y);
void dfs_helper(cell* grid, const int x, const int y);
void add_char_at(WINDOW* win, int x, int y, char input);

#endif
