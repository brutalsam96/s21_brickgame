#ifndef FSM_
#define FSM_

#include <stdbool.h>
#include "constants.h"
#include "tetromino.h"
#include <stdlib.h>
#include <ncurses.h>
#include <stdbool.h>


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

#endif

