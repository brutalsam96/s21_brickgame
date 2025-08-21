#ifndef FSM_
#define FSM_

#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>

#include "constants.h"
#include "tetromino.h"

// User actions
typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

// Game state (if needed)
typedef enum {
  STATE_MENU,
  STATE_PLAYING,
  STATE_PAUSE,
  STATE_GAMEOVER,
  STATE_EXIT
} GameState_t;

// Externs for global variables
extern Shape_t current_shape;
extern int score;
extern int high_score;
extern int level;
extern GameState_t GAME_STATE;

// Macros
#define GET_RANDOM_SHAPE() (FIGURES[rand() % 7])

// Function prototypes
void manage_state(UserAction_t action);
void rotate_shape(Shape_t *shape);
void lock_tetromino();
void spawn_new_tetromino();
bool check_collision(Shape_t shape);
int clear_full_lines();
void menu_logic(int ch);
void load_high_score(void);
void save_high_score(void);
void recalc_level(void);

#endif
