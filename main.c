#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>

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
char getch();
void draw_game(cell* grid, struct position* pos);
void draw_end(cell* grid, struct position* pos);
void update_player(cell* grid, struct position* pos, Scene *scene);
void update_state(cell* grid, struct position* pos, Scene *scene);
int dfs(cell* grid, struct position* pos);

int main() {
  Scene scene = game;
  const int SEED = 67;
  srand(SEED);
  cell map[GRID_SIZE][GRID_SIZE];
  struct position player_position;
  player_position.x = 8;
  player_position.y = 8;
  generate_map(*map, &SEED);

  while (1) {
    if (scene == game) {
      update_player(*map, &player_position, &scene);
      draw_game(*map,&player_position);
    } else {
      draw_end(*map, &player_position);
      update_player(*map, &player_position, &scene);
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
        update_cell(grid,j + 1, i);
        update_cell(grid, j + 1, i + 1);
        update_cell(grid, j + 1, i - 1);
        update_cell(grid, j - 1, i);
        update_cell(grid, j - 1, i + 1);
        update_cell(grid, j - 1, i - 1);
        update_cell(grid, j, i + 1);
        update_cell(grid, j, i - 1);
      }
    } 
  } 
}

void update_cell(cell* grid, const int x, const int y) {
  if (x >= 0 && x <= GRID_SIZE - 1 && y >= 0 && y <= GRID_SIZE - 1) {
    grid[x][y]->surrounding_bombs++;
  }
}

void update_player(cell* grid, struct position *pos, Scene *scene) {
  char input = getch();
  printf("%c\n", input);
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
    dfs(grid, pos);
  }
  grid[pos->x][pos->y]->state = seen;   
}

int dfs(cell* grid, struct position* pos) {
  grid[pos->x][pos->y]->state = seen;
  struct position searched_pos;
  if(grid[pos->x][pos->y - 1]->surrounding_bombs == 0 && grid[pos->x][pos->y - 1]->state != seen && pos->y - 1 >= 0) {
    searched_pos.x = pos->x;
    searched_pos.y = pos->y - 1;
    dfs(grid, &searched_pos);
  } else if (!grid[pos->x][pos->y - 1]->is_bomb && pos->y - 1 >= 0) {
    grid[pos->x][pos->y - 1]->state = seen;
  }
  if (grid[pos->x - 1][pos->y]->surrounding_bombs == 0 && grid[pos->x - 1][pos->y]->state != seen && pos->x - 1 >= 0) {
    searched_pos.x = pos->x - 1;
    searched_pos.y = pos->y;
    dfs(grid, &searched_pos);
  } else if (!grid[pos->x - 1][pos->y]->is_bomb && pos->x - 1 >= 0) {
    grid[pos->x - 1][pos->y]->state = seen;
  }

  if (grid[pos->x + 1][pos->y]->surrounding_bombs == 0 && grid[pos->x + 1][pos->y]->state != seen && pos->x + 1 < GRID_SIZE) {
    searched_pos.x = pos->x + 1;
    searched_pos.y = pos->y;
    dfs(grid, &searched_pos);
  } else if (!grid[pos->x + 1][pos->y]->is_bomb && pos->x + 1 < GRID_SIZE) {
    grid[pos->x + 1][pos->y]->state = seen;
  }

  if (grid[pos->x][pos->y + 1]->surrounding_bombs == 0 && grid[pos->x][pos->y + 1]->state != seen && pos->y + 1 < GRID_SIZE) {
    searched_pos.x = pos->x;
    searched_pos.y = pos->y + 1;
    dfs(grid, &searched_pos);
  } else if (!grid[pos->x][pos->y + 1]->is_bomb && pos->y + 1 < GRID_SIZE) {
    grid[pos->x][pos->y + 1]->state = seen;
  }

  return 0;
}

void draw_game(cell* grid, struct position* pos) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[j][i]->state == flagged) {
        printf("f  ");
      } else if (grid[j][i]->state == seen) {
        if (j == pos->x && i == pos->y) {
          if(grid[pos->x][pos->y]->is_bomb) {
            printf("*  ");
          } else {
            printf("p  ");
          }
        } else {
          printf("%d  ", grid[j][i]->surrounding_bombs);
        }
      } else {
        if (j == pos->x && i == pos->y) {
          printf("p  ");
        } else {
          printf("   ");
        }
      } 
    }
    printf("\n");
  } 
}

void draw_end(cell* grid, struct position* pos) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if(grid[j][i]->is_bomb) {
        printf("*  ");
      } else {
        printf("   ");
      }
    }
    printf("\n");
  }
}

char getch() {
  char buf = 0;
  struct termios old = {0};
  if (tcgetattr(0, &old) < 0)
          perror("tcsetattr()");
  old.c_lflag &= ~ICANON;
  old.c_lflag &= ~ECHO;
  old.c_cc[VMIN] = 1;
  old.c_cc[VTIME] = 0;
  if (tcsetattr(0, TCSANOW, &old) < 0)
          perror("tcsetattr ICANON");
  if (read(0, &buf, 1) < 0)
          perror ("read()");
  old.c_lflag |= ICANON;
  old.c_lflag |= ECHO;
  if (tcsetattr(0, TCSADRAIN, &old) < 0)
          perror ("tcsetattr ~ICANON");
  return (buf);
}



