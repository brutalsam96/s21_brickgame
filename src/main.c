#include <ncurses.h>
#include <stdlib.h>
#include "inc/constants.h"
#include "inc/fsm.h"

#define INFO_WIDTH 20

void draw_game_field() {
    // Draw border
    for (int y = 0; y <= GAME_AREA_HEIGHT; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, GAME_AREA_WIDTH + 1, '|');
    }
    for (int x = 0; x <= GAME_AREA_WIDTH + 1; x++) {
        mvaddch(0, x, '-');
        mvaddch(GAME_AREA_HEIGHT, x, '-');
    }
    // Draw game area
    for (int y = 0; y < GAME_AREA_HEIGHT; y++) {
        for (int x = 0; x < GAME_AREA_WIDTH; x++) {
            if (GAME_AREA[x][y]) {
                mvaddch(y + 1, x + 1, '#');
            } else {
                mvaddch(y + 1, x + 1, ' ');
            }
        }
    }
    // Draw current tetromino
    for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
        for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
            if (current_shape.max_shape[i][j]) {
                int x = current_shape.x + j;
                int y = current_shape.y + i;
                if (x >= 0 && x < GAME_AREA_WIDTH && y >= 0 && y < GAME_AREA_HEIGHT) {
                    mvaddch(y + 1, x + 1, '@');
                }
            }
        }
    }
}

void draw_info_field() {
    int x0 = GAME_AREA_WIDTH + 4;
    mvprintw(2, x0, "Score: %d", score);
    mvprintw(4, x0, "Controls:");
    mvprintw(5, x0, "Left/Right: Arrow");
    mvprintw(6, x0, "Down: Arrow");
    mvprintw(7, x0, "Rotate: Up");
    mvprintw(8, x0, "Quit: q");
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    manage_state(Start);

    int ch;
    while (1) {
        clear();
        draw_game_field();
        draw_info_field();
        refresh();

        ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_LEFT) manage_state(Left);
        if (ch == KEY_RIGHT) manage_state(Right);
        if (ch == KEY_DOWN) manage_state(Down);
        if (ch == KEY_UP) manage_state(Up);

        // Auto drop
        static int tick = 0;
        tick++;
        if (tick > 10000) { // crude timing, adjust as needed
            manage_state(Down);
            tick = 0;
        }
    }
    endwin();
    return 0;
}
