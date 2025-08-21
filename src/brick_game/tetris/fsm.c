#include "fsm.h"

Shape_t current_shape;
GameState_t GAME_STATE;
int high_score = 0;
int level = 1;

void rotate_shape(Shape_t *shape) {
  int min_row = MAX_SHAPE_SIZE, max_row = -1, min_col = MAX_SHAPE_SIZE,
      max_col = -1;
  for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
    for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
      if (shape->max_shape[i][j]) {
        if (i < min_row) min_row = i;
        if (i > max_row) max_row = i;
        if (j < min_col) min_col = j;
        if (j > max_col) max_col = j;
      }
    }
  }
  int height = max_row - min_row + 1;
  int width = max_col - min_col + 1;
  if (height <= 0 || width <= 0) return;  // Nothing to rotate

  int sub[MAX_SHAPE_SIZE][MAX_SHAPE_SIZE] = {0};
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      sub[i][j] = shape->max_shape[min_row + i][min_col + j];
    }
  }

  int rotated[MAX_SHAPE_SIZE][MAX_SHAPE_SIZE] = {0};
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      rotated[i][height - 1 - j] = sub[j][i];
    }
  }

  for (int i = 0; i < MAX_SHAPE_SIZE; i++)
    for (int j = 0; j < MAX_SHAPE_SIZE; j++) shape->max_shape[i][j] = 0;

  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      shape->max_shape[i][j] = rotated[i][j];
    }
  }
}

int score = 0;

static const char *get_high_score_path(void) {
  const char *env = getenv("TETRIS_SCORE_FILE");
  if (env && *env) return env;
  return ".tetris_high_score";
}

void load_high_score(void) {
  high_score = 0;
  const char *path = get_high_score_path();
  FILE *f = fopen(path, "r");
  if (!f) return;
  if (fscanf(f, "%d", &high_score) != 1) {
    high_score = 0;
  }
  fclose(f);
}

void save_high_score(void) {
  const char *path = get_high_score_path();
  FILE *f = fopen(path, "w");
  if (!f) return;
  fprintf(f, "%d\n", high_score);
  fclose(f);
}

void recalc_level(void) {
  int new_level = score / 300 + 1;
  if (new_level < 1) new_level = 1;
  if (new_level > 10) new_level = 10;
  level = new_level;
}

int clear_full_lines() {
  int lines_cleared = 0;
  for (int y = 0; y < GAME_AREA_HEIGHT; y++) {
    int full = 1;
    for (int x = 0; x < GAME_AREA_WIDTH; x++) {
      if (GAME_AREA[x][y] == 0) {
        full = 0;
        break;
      }
    }
    if (full) {
      lines_cleared++;
      for (int row = y; row > 0; row--) {
        for (int col = 0; col < GAME_AREA_WIDTH; col++) {
          GAME_AREA[col][row] = GAME_AREA[col][row - 1];
        }
      }
      for (int col = 0; col < GAME_AREA_WIDTH; col++) {
        GAME_AREA[col][0] = 0;
      }
    }
  }
  return lines_cleared;
}

void lock_tetromino() {
  for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
    for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
      if (current_shape.max_shape[i][j]) {
        int x = current_shape.x + j;
        int y = current_shape.y + i;
        if (x >= 0 && x < GAME_AREA_WIDTH && y >= 0 && y < GAME_AREA_HEIGHT) {
          GAME_AREA[x][y] = current_shape.color;
        }
      }
    }
  }
  int lines = clear_full_lines();
  if (lines == 1)
    score += 100;
  else if (lines == 2)
    score += 300;
  else if (lines == 3)
    score += 700;
  else if (lines >= 4)
    score += 1500;
  recalc_level();
  if (score > high_score) {
    high_score = score;
    save_high_score();
  }
}

void spawn_new_tetromino() {
  current_shape = GET_RANDOM_SHAPE();
  current_shape.x = (GAME_AREA_WIDTH / 2) - 2;
  current_shape.y = 0;
}

void menu_logic(int ch) {
  if (ch == '\n' || ch == KEY_ENTER) {
    GAME_STATE = STATE_PLAYING;
  } else if (ch == 'q' || ch == 'Q') {
    GAME_STATE = STATE_EXIT;
  }
}

void manage_state(UserAction_t action) {
  Shape_t temp = current_shape;

  switch (action) {
    case Start:
      spawn_new_tetromino();
      GAME_STATE = STATE_PLAYING;
      level = 1;
      recalc_level();
      break;
    case Pause:
      if (GAME_STATE == STATE_PLAYING) {
        GAME_STATE = STATE_PAUSE;
      } else if (GAME_STATE == STATE_PAUSE) {
        GAME_STATE = STATE_PLAYING;
      }
      break;
    case Terminate:
      GAME_STATE = STATE_EXIT;
      break;
    case Left:
      if (GAME_STATE != STATE_PLAYING) break;
      temp.x--;
      if (!check_collision(temp)) current_shape.x--;
      break;
    case Right:
      if (GAME_STATE != STATE_PLAYING) break;
      temp.x++;
      if (!check_collision(temp)) current_shape.x++;
      break;
    case Down:
      if (GAME_STATE != STATE_PLAYING) break;
      temp.y++;
      if (!check_collision(temp)) {
        current_shape.y++;
      } else {
        lock_tetromino();
        spawn_new_tetromino();
        if (check_collision(current_shape)) {
          for (int x = 0; x < GAME_AREA_WIDTH; x++)
            for (int y = 0; y < GAME_AREA_HEIGHT; y++) GAME_AREA[x][y] = 0;
          GAME_STATE = STATE_GAMEOVER;
        }
      }
      break;
    case Action:
      if (GAME_STATE != STATE_PLAYING) break;
      rotate_shape(&temp);
      if (!check_collision(temp)) rotate_shape(&current_shape);
      break;
    default:
      break;
  }
  if (GAME_STATE == STATE_GAMEOVER) {
    clear();
    mvprintw(10, 5, "GAME OVER!");
    mvprintw(12, 5, "Press any key to exit...");
    refresh();
    nodelay(stdscr, FALSE);
    getch();
    nodelay(stdscr, TRUE);
    GAME_STATE = STATE_EXIT;
  }
}

bool check_collision(Shape_t shape) {
  for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
    for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
      if (shape.max_shape[i][j]) {
        int x = shape.x + j;
        int y = shape.y + i;
        if (x < 0 || x >= GAME_AREA_WIDTH || y < 0 || y >= GAME_AREA_HEIGHT) {
          return true;
        }
        if (GAME_AREA[x][y]) {
          return true;
        }
      }
    }
  }
  return false;
}
