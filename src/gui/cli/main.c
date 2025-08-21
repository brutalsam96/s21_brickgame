#include <ncurses.h>
#include <stdlib.h>
#include "brick_game/tetris/constants.h"
#include "brick_game/tetris/fsm.h"
#include <time.h>

#define INFO_WIDTH 20

void draw_game_field() {
    for (int y = 0; y <= GAME_AREA_HEIGHT; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, GAME_AREA_WIDTH + 1, '|');
    }
    for (int x = 0; x <= GAME_AREA_WIDTH + 1; x++) {
        mvaddch(0, x, '-');
        mvaddch(GAME_AREA_HEIGHT, x, '-');
    }
    for (int y = 0; y < GAME_AREA_HEIGHT; y++) {
        for (int x = 0; x < GAME_AREA_WIDTH; x++) {
            if (GAME_AREA[x][y]) {
                attron(COLOR_PAIR(GAME_AREA[x][y]));
                mvaddch(y + 1, x + 1, '#');
                attroff(COLOR_PAIR(GAME_AREA[x][y]));
            } else {
                mvaddch(y + 1, x + 1, ' ');
            }
        }
    }
    for (int i = 0; i < MAX_SHAPE_SIZE; i++) {
        for (int j = 0; j < MAX_SHAPE_SIZE; j++) {
            if (current_shape.max_shape[i][j]) {
                int x = current_shape.x + j;
                int y = current_shape.y + i;
                if (x >= 0 && x < GAME_AREA_WIDTH && y >= 0 && y < GAME_AREA_HEIGHT) {
                    attron(COLOR_PAIR(current_shape.color));
                    mvaddch(y + 1, x + 1, '@');
                    attroff(COLOR_PAIR(current_shape.color));
                }
            }
        }
    }
}

void draw_info_field() {
    int x0 = GAME_AREA_WIDTH + 4;
if (GAME_STATE == STATE_PAUSE) mvprintw(5, x0 - 11, "PAUSED");
    mvprintw(2, x0, "Score: %d", score);
    mvprintw(4, x0, "Controls:");
    mvprintw(5, x0, "Left/Right: Arrow");
    mvprintw(6, x0, "Down: Arrow");
    mvprintw(7, x0, "Rotate: Up");
    mvprintw(8, x0, "Quit: q");
    mvprintw(9, x0, "Pause: p");
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(4, COLOR_GREEN, COLOR_BLACK);
        init_pair(5, COLOR_RED, COLOR_BLACK);
        init_pair(6, COLOR_BLUE, COLOR_BLACK);
        init_pair(7, COLOR_WHITE, COLOR_BLACK);
    }

    GAME_STATE = STATE_MENU;

    while (1) {
        if (GAME_STATE == STATE_MENU) {
            score = 0;
            for (int x = 0; x < GAME_AREA_WIDTH; x++)
                for (int y = 0; y < GAME_AREA_HEIGHT; y++)
                    GAME_AREA[x][y] = 0;
            clear();
            mvprintw(5, 5, "Tetris");
            mvprintw(7, 5, "Press ENTER to Play");
            mvprintw(8, 5, "Press Q to Exit");
            refresh();
            int menu_ch = ERR;
            nodelay(stdscr, FALSE);
            while (1) {
                menu_ch = getch();
                if (menu_ch == 'q' || menu_ch == 'Q' || menu_ch == '\n' || menu_ch == KEY_ENTER) break;
            }
            nodelay(stdscr, TRUE);
            menu_logic(menu_ch);
            if (GAME_STATE == STATE_EXIT) break;
            manage_state(Start);
        }
        while (GAME_STATE == STATE_PLAYING || GAME_STATE == STATE_PAUSE) {
            erase();
            draw_game_field();
            draw_info_field();
            refresh();

            int ch = getch();
            if (ch == 'q') manage_state(Terminate);
            if (ch == KEY_LEFT) manage_state(Left);
            if (ch == KEY_RIGHT) manage_state(Right);
            if (ch == KEY_DOWN) manage_state(Down);
            if (ch == ' ') manage_state(Action);
            if (ch == 'p') manage_state(Pause);

            if (GAME_STATE == STATE_EXIT) break;
            if (GAME_STATE == STATE_MENU) break;

            static int tick = 0;
            if (GAME_STATE == STATE_PLAYING) {
                tick++;
                if (tick > 13000) {
                    manage_state(Down);
                    tick = 0;
                }
            }
        }
        if (GAME_STATE == STATE_EXIT) break;
    }
    endwin();
    return 0;
}

