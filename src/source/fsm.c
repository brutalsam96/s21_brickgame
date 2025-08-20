#include <stdbool.h>
#include "../inc/fsm.h"

// Global variable for the current falling tetromino
Shape_t current_shape;

// Placeholder for rotation logic
void rotate_shape(Shape_t *shape) {
    // Simple clockwise rotation for 4x4 matrix
    int temp[MAX_SHAPE_SIZE][MAX_SHAPE_SIZE];
    for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
        for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
            temp[j][MAX_SHAPE_SIZE - 1 - i] = shape->max_shape[i][j];
        }
    }
    for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
        for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
            shape->max_shape[i][j] = temp[i][j];
        }
    }
}

int score = 0;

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
            // Move all rows above down
            for (int row = y; row > 0; row--) {
                for (int col = 0; col < GAME_AREA_WIDTH; col++) {
                    GAME_AREA[col][row] = GAME_AREA[col][row - 1];
                }
            }
            // Clear the top row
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
    score += lines * 100;
}

void spawn_new_tetromino() {
    current_shape = GET_RANDOM_SHAPE();
    current_shape.x = (GAME_AREA_WIDTH / 2) - 2;
    current_shape.y = 0;
}

void manage_state(UserAction_t action) {
    Shape_t temp = current_shape;
    switch (action)
    {
      case Start:
        // Initialize or reset current_shape if needed
        spawn_new_tetromino();
        break;
      case Pause:
        // Handle pause logic
        break;
      case Terminate:
        // Handle termination logic
        break;
      case Left:
        temp.x--;
        if (!check_collision(temp)) current_shape.x--;
        break;
      case Right:
        temp.x++;
        if (!check_collision(temp)) current_shape.x++;
        break;
      case Down:
        temp.y++;
        if (!check_collision(temp)) {
            current_shape.y++;
        } else {
            lock_tetromino();
            spawn_new_tetromino();
            if (check_collision(current_shape)) {
                // Game over logic: could set a flag or state
                // For now, just reset the game area (placeholder)
                for (int x = 0; x < GAME_AREA_WIDTH; x++)
                    for (int y = 0; y < GAME_AREA_HEIGHT; y++)
                        GAME_AREA[x][y] = 0;
            }
        }
        break;
      case Up: // Rotate
        rotate_shape(&temp);
        if (!check_collision(temp)) rotate_shape(&current_shape);
        break;
      case Action:
        // Handle drop or other action
        break;
      default:
        break;
    }
}

bool check_collision(Shape_t shape) {
    for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
        for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
            if (shape.max_shape[i][j]) {
                int x = shape.x + j;
                int y = shape.y + i;
                // Check bounds
                if (x < 0 || x >= GAME_AREA_WIDTH || y < 0 || y >= GAME_AREA_HEIGHT) {
                    return true;
                }
                // Check collision with existing blocks
                if (GAME_AREA[x][y]) {
                    return true;
                }
            }
        }
    }
    return false;
}


// void manage_state(GameState_t *state) {
//     int ch = getch();
//     switch (*state)
//     {
//     case STATE_MENU:
//         clear();
//         mvprintw(5,5, "Tetris - Press ENTER To Play, Q to Quit");
//         refresh();
//         if(ch == '\n') *state = STATE_PLAYING; 
//         if(ch == 'q') *state = STATE_EXIT; 
//         break;
        
//     case STATE_PLAYING:
//         if (ch == KEY_LEFT && !check_collision(px-1, py)) px--;
//         if (ch == KEY_RIGHT && !check_collision(px+1, py)) px++;
//         if (ch == KEY_DOWN && !check_collision(px, py+1)) py++;
//         if (ch == 'p') state = PAUSE;
    
//     default:
//         break;
//     }

// }