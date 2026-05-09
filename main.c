#include "main.h"

int main() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  int max_x;
  int max_y;
  int spacing = 2; // To make grid look square-ish.
  getmaxyx(stdscr, max_y, max_x);
  WINDOW* board = newwin(GRID_SIZE, GRID_SIZE * spacing, max_y / 2 - GRID_SIZE / 2, max_x / 2 - GRID_SIZE * spacing / 2);
  box(board, 0, 0);
  start_color();
  use_default_colors();
  init_pair(1, COLOR_RED, COLOR_BLACK);
  init_pair(2, COLOR_GREEN, COLOR_BLACK);
  init_pair(3, COLOR_YELLOW, COLOR_BLACK);
  init_pair(4, COLOR_WHITE, COLOR_BLACK);
  init_pair(5, COLOR_BLACK, COLOR_BLACK);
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
        update_cell(grid, j + 1, i);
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
        grid[pos->x][pos->y]->symbol = 'f';
      } else if (grid[pos->x][pos->y]->state == flagged) {
        grid[pos->x][pos->y]->state = hidden;
        grid[pos->x][pos->y]->symbol = ' ';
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
  grid[pos->x][pos->y]->symbol = '0' + grid[pos->x][pos->y]->surrounding_bombs; // Translating numbers into letters.
}

void dfs(cell* grid, const int x, const int y) {
  grid[x][y]->state = seen;
  grid[x][y]->symbol = '0' + grid[x][y]->surrounding_bombs;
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
      grid[x][y]->symbol = '0';
      dfs(grid, x, y);
    } else if (/*grid[x][y]->is_bomb == false &&*/ grid[x][y]->state != seen) {
      grid[x][y]->state = seen;
      grid[x][y]->symbol = '0' + grid[x][y]->surrounding_bombs;
    }
  }
}

void draw_game(cell* grid, struct position* pos, WINDOW* board) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (j == pos->x && i == pos->y) {
        add_char_at(board, j - 1, i, '[');
        add_char_at(board, j + 1, i, ']');
      }
      add_char_at(board, j, i, grid[j][i]->symbol);


      if (grid[j][i]->state == flagged) {
        attron(COLOR_PAIR(1));
        add_char_at(board, j, i, 'f');
        attroff(COLOR_PAIR(1));
      } else if (grid[j][i]->state == seen) {
        if (j == pos->x && i == pos->y) {
          if(grid[pos->x][pos->y]->is_bomb) {
            attron(COLOR_PAIR(4));
            add_char_at(board, j, i, '*');
            attroff(COLOR_PAIR(4));
          } else {
            attron(COLOR_PAIR(3));
            add_char_at(board, j, i, 'p');
            attroff(COLOR_PAIR(3));
          }
        } else {
          attron(COLOR_PAIR(2));
          add_char_at(board, j, i, grid[j][i]->surrounding_bombs + '0');
          attroff(COLOR_PAIR(2));
        }
      } else {
        if (j == pos->x && i == pos->y) {
          attron(COLOR_PAIR(3));
          add_char_at(board, j, i, 'p');
          attroff(COLOR_PAIR(3));
        } else {
          attron(COLOR_PAIR(5));
          add_char_at(board, j, i, ' ');
          attroff(COLOR_PAIR(5));
        }
      } 
    }
  } 
  wrefresh(board);
}

void add_char_at(WINDOW* win, int x, int y, char input) {
  x *= 2;
  mvwaddch(win, y, x, input);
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


