#include "../inc/tetromino.h"
#include "../inc/constants.h"

int GAME_AREA[GAME_AREA_WIDTH][GAME_AREA_HEIGHT] = {0};

Shape_t FIGURES[7] = {
    // I
    {.x = 4,
     .y = 0,
     .color = 1,
     .max_shape = {{1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // O
    {.x = 4,
     .y = 0,
     .color = 2,
     .max_shape = {{1, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // T
    {.x = 4,
     .y = 0,
     .color = 3,
     .max_shape = {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // S
    {.x = 4,
     .y = 0,
     .color = 4,
     .max_shape = {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // Z
    {.x = 4,
     .y = 0,
     .color = 5,
     .max_shape = {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // L
    {.x = 4,
     .y = 0,
     .color = 6,
     .max_shape = {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    // J
    {.x = 4,
     .y = 0,
     .color = 7,
     .max_shape = {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}}
};