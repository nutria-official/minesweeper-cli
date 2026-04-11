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


int main() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  int max_x;
  int max_y;
  int spacing = 3; // To make grid look square-ish.
  getmaxyx(stdscr, max_y, max_x);
  WINDOW* board = newwin(GRID_SIZE * 3, GRID_SIZE * spacing, max_y / 2 - GRID_SIZE / 2, max_x / 2 - GRID_SIZE * spacing / 2);
  Scene scene = game;
  const int SEED = time(NULL);
  srand(SEED);
  cell map[GRID_SIZE][GRID_SIZE];
  struct position player_position;
  player_position.x = 8;
  player_position.y = 8;
  generate_map(*map, &SEED);

  while (1) {
    if (scene == game) {
      update_player(*map, &player_position, &scene);
      draw_game(*map,&player_position, board);
    } else {
      draw_end(*map, &player_position, board);
      update_player(*map, &player_position, &scene);
      delwin(board);
    }
  }
  return 0;
}

void generate_map(cell* grid, const int *SEED) {
  const float chance_for_bomb = 0.2; // Has to be divisable with 10 without remainder.
  const int bomb_factor = ceil(10 * chance_for_bomb); 

  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
    grid[j][i]->state = hidden;
    grid[j][i]->surrounding_bombs = 0;
    }
  }
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (rand() % 10 - bomb_factor == 0) {
        grid[j][i]->is_bomb = true;
        update_cell(grid, j, i - 1);
        update_cell(grid, j + 1, i - 1);
        update_cell(grid,j + 1, i);
        update_cell(grid, j + 1, i + 1);
        update_cell(grid, j, i + 1);
        update_cell(grid, j - 1, i + 1);
        update_cell(grid, j - 1, i);
        update_cell(grid, j - 1, i - 1);
      }
    } 
  } 
}

void update_cell(cell* grid, const int x, const int y) {
  if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
    grid[x][y]->surrounding_bombs++;
  }
}

void update_player(cell* grid, struct position *pos, Scene *scene) {
  char input = getch();
  switch(input) {
    case 'h':
      if (pos->x > 0) {
        pos->x--;
      }
      break;
    case 'j':
      if (pos->y < GRID_SIZE - 1) {
        pos->y++;
      }
      break;
    case 'k':
      if (pos->y > 0) {
        pos->y--;
      }
      break;
    case 'l':
      if (pos->x < GRID_SIZE - 1) {
       pos->x++;
      }
      break;
    case 'f':
      if (grid[pos->x][pos->y]->state != seen && grid[pos->x][pos->y]->state != flagged) {
        grid[pos->x][pos->y]->state = flagged;
      } else if (grid[pos->x][pos->y]->state == flagged) {
        grid[pos->x][pos->y]->state = hidden;
      }
      break;
    case ' ':
      update_state(grid, pos, scene);
      break;
    default:
      break;
  }
}

void update_state(cell *grid, struct position* pos, Scene *scene) {
  if (grid[pos->x][pos->y]->is_bomb) {
    *scene = end; 
  } else if (grid[pos->x][pos->y]->surrounding_bombs == 0) {
    dfs(grid, pos->x, pos->y);
  }
  grid[pos->x][pos->y]->state = seen;   
}

void dfs(cell* grid, const int x, const int y) {
  grid[x][y]->state = seen;
  dfs_helper(grid, x,y - 1);
  dfs_helper(grid, x + 1, y - 1);
  dfs_helper(grid, x + 1, y);
  dfs_helper(grid, x + 1, y + 1);
  dfs_helper(grid, x, y + 1);
  dfs_helper(grid, x - 1, y + 1);
  dfs_helper(grid, x - 1, y);
  dfs_helper(grid, x - 1, y - 1);
}

void dfs_helper(cell* grid, const int x, const int y) {
  if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE ) {
    if (grid[x][y]->surrounding_bombs == 0 && grid[x][y]->state != seen) {
      grid[x][y]->state = seen;
      dfs(grid, x, y);
    } else if (grid[x][y]->is_bomb == false && grid[x][y]->state != seen) {
      grid[x][y]->state = seen;
    }
  }
}

void draw_game(cell* grid, struct position* pos, WINDOW* board) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[j][i]->state == flagged) {
        add_char_at(board, j, i, 'f');
      } else if (grid[j][i]->state == seen) {
        if (j == pos->x && i == pos->y) {
          if(grid[pos->x][pos->y]->is_bomb) {
            add_char_at(board, j, i, '*');
          } else {
            add_char_at(board, j, i, 'p');
          }
        } else {
          add_char_at(board, j, i, grid[j][i]->surrounding_bombs + '0');
        }
      } else {
        if (j == pos->x && i == pos->y) {
          add_char_at(board, j, i, 'p');
        } else {
          add_char_at(board, j, i, ' ');
        }
      } 
    }
  } 
  wrefresh(board);
}

void add_char_at(WINDOW* win, int x, int y, char input) {
  x *= 3;
  mvwprintw(win, y, x, "%c  ", input);
}

void draw_end(cell* grid, struct position* pos, WINDOW* board) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if(grid[j][i]->is_bomb) {
        add_char_at(board, j, i, '*');
      } else {
        add_char_at(board, j, i, ' ');
      }
    }
  }
  wrefresh(board);
}


